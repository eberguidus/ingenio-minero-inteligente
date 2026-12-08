// =====================================================================
//  Rev. F · 05/12/2026 · Pestaña CALIBRACION completa en MODO_PLC:
//    1 encoder (mm/pulso, asistente) · 2 cinta CT-03 (velocidad nominal, atasco, vel. baja)
//    3 caja XRT (presencia/color, ultima roca) · 4 distancia haz->aleta DM[1] (aprender)
//    5 prueba de sensores de la planta. Requiere el programa del PLC Rev F (firma 802);
//    con el Rev E (firma 801) todo sigue funcionando menos el asistente del encoder y "aprender".
//  Rev. E · 02/12/2026 21:50 · HMI nueva para MODO_PLC (hmi_plc.h)
//  Pestañas: Planta · Manual · Calibracion · Alarmas · Mantenimiento · Acerca de
//  Busca "plcRev" para confirmar que es esta version
// =====================================================================
// =====================================================================
//  INGENIO MINERO INTELIGENTE · Clasificador CT-03 · ESP32 + HMI industrial
//  Rev. D 02/12/2026: diagnostico RS-485 en la HMI y busqueda de 6 mapeos de memoria DM
//  Rev. C 02/12/2026: modo MANUAL del PLC -> la HMI enciende CT-03, AV-01, zaranda, CT-01 y la aleta por separado (DM[120], vida DM[121])
//  Rev. B 02/12/2026: MODO_PLC = supervisor del PLC T100MD por RS-485 (Modbus RTU), pestana "Planta PLC"
//  12/11/2026 · Placa "ESP32 Dev Module" · Particion "Default 4MB with spiffs"
//  Librerias: solo las del paquete esp32 (WiFi, WebServer, LittleFS, Preferences)
//
//  HMI (sin internet): red CT03-HMI · clave ingenio2026 · http://192.168.4.1
//   - Planta completa (CT-03 en linea; demas equipos: fase 2 con el PLC)
//   - Alarmas con prioridad y reconocimiento (estilo ISA-18.2)
//   - Mantenimiento preventivo por equipo (horas, metros, ciclos, dias)
//   - Salud de componentes, paradas, disponibilidad, tendencias
//   - Diagnostico de entradas/salidas con analizador logico
//   - Base de datos (respaldo/restauracion/exportar) y Calibracion (en Mantenimiento) y MARCHA/REANUDAR desde la HMI con clave de operador
//  Base de datos local: NVS (contadores) + LittleFS /hist.csv (eventos con fecha)
//  Acerca de: AUTOR Eber Condori Fernandez · PATROCINADOR NEWTEL · COLABORADOR Claude (Anthropic)
//  FERIA DE INNOVACION TECNOLOGICA 2026
//  Contactos de la feria: /leads.csv?k=CLAVE_LEADS (formulario "Acerca de")
// =====================================================================
#include <WiFi.h>
#include <WebServer.h>
#include <LittleFS.h>
#include <Preferences.h>
#include <time.h>
#include <sys/time.h>
#include <ctype.h>
#include <math.h>
#include "hmi_page.h"
#include "hmi_plc.h"        // pagina del modo PLC (Rev. F)
#include "hmi_assets.h"

// Tipos usados como parametros (van arriba: el IDE de Arduino genera los prototipos antes que el codigo)
struct Cal { uint16_t ver; float dist; uint16_t tAleta; float mm; uint8_t dc, pl, cl; uint16_t fPres, tAtasco; uint8_t velBaja; };
const uint16_t CAL_VER = 2;   // v2: distancia con decimales (disparo interpolado)

// ---------- WiFi de la HMI ----------
const char* AP_SSID = "CT03-HMI";
const char* AP_PASS = "ingenio2026";      // minimo 8 caracteres
const char* CLAVE_LEADS = "newtel2026";   // clave para descargar los contactos de la feria
const char* CLAVE_OPER  = "ct03";        // clave de operador: MARCHA y CALIBRACION desde la HMI (cambiala)

// ---------- MODO PLC (Rev. B) ----------
// 1: el PLC T100MD manda la planta y el ESP32 SOLO supervisa por RS-485 (no toca motor ni aleta).
// 0: el ESP32 controla CT-03 solo (respaldo, como en la feria). NUNCA los dos conectados a la vez.
#define MODO_PLC 1
const int P_485_RX = 16;   // RO del MAX3485
const int P_485_TX = 17;   // DI del MAX3485
const int P_485_DE = 4;    // DE y RE del MAX3485 (unidos)
const uint8_t PLC_ID = 1;  // ID del PLC (TRiLOGI: Change PLC ID)
const uint32_t BAUDS[] = {38400, 19200, 9600};   // se prueban en orden hasta que el PLC responde

// ---------- Pines ----------
const int P_ENC    = 34;  // encoder LJ12A3 (por divisor)      - solo entrada
const int P_PRES   = 35;  // presencia G18 (por divisor)       - solo entrada
const int P_CLAR   = 32;  // color IR E3F (por divisor)
const int P_MARCHA = 25;  // pulsador NA a GND
const int P_PARO   = 26;  // PARO + SETA (NC, en serie) a GND
const int P_MOTOR  = 27;  // S del modulo de rele
const int P_SOL    = 33;  // SSR (+) del solenoide
const int P_LED    = 2;   // LED azul de la placa = cinta en marcha

// ---------- CALIBRAR ----------
float DIST_PULSOS = 20.0;        // pulsos del haz a la aleta (admite decimales: el disparo se interpola entre pulsos)
unsigned long T_ALETA_MS = 300;  // tiempo de aleta activa
float MM_POR_PULSO = 27.0;       // mm de banda por pulso
bool DISPARA_CLARA = false;      // false: la aleta actua con piedra OSCURA (mineral)
bool PRES_LOW = true;            // sensor activo = pin en LOW (NPN). Si sale al reves: false
bool CLAR_LOW = true;            // idem para el IR
unsigned long F_PRES_MS = 10;   // filtro de la presencia (ms)
//  (estos valores son los de FABRICA: la HMI > Mantenimiento > Calibracion los cambia y guarda en NVS)
bool RELE_OPEN_DRAIN = false;    // false: rele 5 V con transistor (S en HIGH = activo)
                                 // true : modulo HL-52S con optoacoplador (IN1 en LOW = activo)
// ---------- Limites de proteccion y alarmas ----------
unsigned long T_ATASCO_MS   = 3000;   // en marcha sin pulsos -> alarma y paro
unsigned long T_ARRANQUE_MS = 3000;   // no evaluar velocidad baja al arrancar
float VEL_BAJA_PCT          = 70;     // % de la velocidad nominal
unsigned long T_PRES_BLOQ   = 8000;   // haz cortado continuo en marcha
unsigned long T_IR_SAT      = 5000;   // IR activo sin piedra en el haz
int  ALETA_MAX_MIN          = 30;     // ciclos/min maximos del solenoide
float ENC_JIT_MAX           = 60;     // % de variacion del periodo del encoder

// ---------- Plan de mantenimiento preventivo ----------
// tipo: 0 horas de motor CT-03 · 1 metros de banda CT-03 · 2 ciclos de aleta · 3 dias calendario
struct Tarea { uint8_t tipo; float intervalo; };
const Tarea PLAN[] = {
  {1, 1000}, // 0  CT-03 banda: tension, tracking, empalme
  {0,   20}, // 1  CT-03 motorreductor: ruido, temperatura, acople
  {0,   50}, // 2  CT-03 rodamientos de rodillos
  {2, 3000}, // 3  CT-03 aleta y solenoide
  {3,    7}, // 4  CT-03 sensores XRT: limpieza de lentes y reflector
  {3,   30}, // 5  CT-03 encoder: distancia sensor-tornillos
  {3,   30}, // 6  Tablero: bornes y fusibles
  {3,   30}, // 7  CT-01 banda y rodillos
  {3,   30}, // 8  AV-01 detector de metales
  {3,   15}, // 9  AV-01 alimentador vibratorio
  {3,   15}, // 10 ZA-01 zaranda
  {3,   15}, // 11 Tablero: convertidores
  {3,   15}, // 12 TK-2 sensores de nivel
};
const int NT = sizeof(PLAN) / sizeof(PLAN[0]);

// ---------- Alarmas (ISA-18.2: activa / reconocida) ----------
enum { A_EMERG, A_ATASCO, A_VELBAJA, A_PRESBLOQ, A_IRSAT, A_DUTY, A_COLA, A_MVENC, A_MPROX, A_ENCJIT, A_HORA, NA };
const char* ALM_TXT[NA] = {"PARO_EMERGENCIA", "ATASCO_CT03", "VELOCIDAD_BAJA_CT03", "PRESENCIA_BLOQUEADA",
                           "IR_SATURADO", "ALETA_SOBRECICLO", "COLA_LLENA", "MANT_VENCIDO", "MANT_PROXIMO",
                           "ENCODER_IRREGULAR", "RELOJ_SIN_SINCRONIZAR"};
struct Alarma { bool activa; bool ack; unsigned long tCambio; };
Alarma AL[NA];

// ---------- Variables de proceso ----------
volatile unsigned long ENC_DEB_US = 25000;   // antirrebote del encoder (us). Calibrable en la HMI
volatile long pulsos = 0;
volatile unsigned long tUltPulso = 0, encDtUs = 0;
volatile unsigned long encHist[8]; volatile uint8_t iEnc = 0;
void IRAM_ATTR isrEnc() {                 // flancos de bajada, antirrebote 5 ms
  unsigned long t = micros();
  if (t - tUltPulso > ENC_DEB_US) { pulsos++; encDtUs = t - tUltPulso; encHist[iEnc] = encDtUs; iEnc = (iEnc + 1) & 7; tUltPulso = t; }
}

// Posicion de la banda en pulsos CON FRACCION: interpola con el tiempo desde el ultimo pulso.
// Quita el error de cuantizacion (1 pulso = ~2,7 cm) que hacia que la aleta se adelante o atrase.
float posEnc() {
  noInterrupts(); long p = pulsos; unsigned long t0 = tUltPulso, dt = encDtUs; interrupts();
  float f = 0;
  if (dt > 0) { f = (float)(micros() - t0) / (float)dt; if (f > 0.95f) f = 0.95f; }   // cinta detenida: no avanza mas
  return p + f;
}
// Clasificacion por VENTANA: el RX y la presencia no miran el mismo punto (estan separados en la caja XRT),
// asi que el RX "cuenta" para la piedra si se activo entre (entrada - VENT_RX) y (salida + VENT_RX), en pulsos.
float VENT_RX = 2.5;               // +- pulsos alrededor de la piedra (calibrable)
unsigned long RX_MIN_MS = 5;       // activaciones del RX mas cortas que esto se ignoran (destellos)
struct RxInt { float a, b; unsigned long ms; };
RxInt rxI[16]; int iRx = 0; bool rxOn = false; float rxIni = 0; unsigned long tRxIni = 0;
struct Pend { float e, s; }; Pend pend[10]; int nPend = 0;
float pEntrada = 0; unsigned long rxUltMs = 0; char rxUltRes = '-';
float cola[10]; int nCola = 0;   // posiciones de disparo (en pulsos, con fraccion)
float pSalida = -1; long encIni = 0; bool encCal = false;   // ayudas de calibracion
bool marcha = false, enHaz = false, vioClara = false;
bool solOn = false; unsigned long tSol = 0;
unsigned long tCambioPres = 0; bool presFilt = false;
int totales = 0, mineral = 0, ganga = 0, aletazos = 0;   // sesion
bool marchaAnt = true; unsigned long tMarcha = 0;
bool paroActivo = false, paroAnt = false, paroRemoto = false;
long pAtasco = 0; unsigned long tAtasco = 0, tArranque = 0;
long pVel = 0; unsigned long tVel = 0; float velMms = 0;
unsigned long tPresOnCont = 0, tIrSinPiedra = 0;
unsigned long aletaT[40]; int iAl = 0;   // tiempos de los ultimos ciclos de aleta
float encJit = 0;
bool enFalla = false; unsigned long tFalla = 0;

// ---------- Base de datos local (NVS) ----------
Preferences db;
struct Hist {
  uint32_t motorS, ciclos, pulsosTot;
  uint32_t arranques, paros, alarmas, piedras, mineral, ganga;
  uint32_t pEmerg, pOper, pHmi, pFalla, fallaS;   // paradas por causa y tiempo perdido por fallas
  uint32_t base[NT];                              // valor del contador (o fecha) al ultimo mantenimiento
  float velNom;                                   // velocidad nominal aprendida (mm/s)
} H;
unsigned long tMotorAcc = 0; long pulsosGuardados = 0; unsigned long tGuardar = 0;

void cargarDB() {
  db.begin("ct03v2", false);
  if (db.getBytesLength("h") == sizeof(H)) db.getBytes("h", &H, sizeof(H));
  else { memset(&H, 0, sizeof(H)); H.velNom = 300; }
}
void guardarDB() {
  noInterrupts(); long p = pulsos; interrupts();
  H.pulsosTot += (uint32_t)(p - pulsosGuardados); pulsosGuardados = p;
  H.motorS += tMotorAcc / 1000; tMotorAcc %= 1000;
  db.putBytes("h", &H, sizeof(H));
}
// ---------- Calibracion (NVS "ct03cal") ----------
Preferences dbc;
Cal calFab;                                       // copia de los valores de fabrica (los del codigo)
void calTomar(Cal& c) {
  c.ver = CAL_VER; c.dist = DIST_PULSOS; c.tAleta = T_ALETA_MS; c.mm = MM_POR_PULSO; c.dc = DISPARA_CLARA;
  c.pl = PRES_LOW; c.cl = CLAR_LOW; c.fPres = F_PRES_MS; c.tAtasco = T_ATASCO_MS; c.velBaja = (uint8_t)VEL_BAJA_PCT;
}
void calAplicar(const Cal& c) {
  DIST_PULSOS = c.dist; T_ALETA_MS = c.tAleta; MM_POR_PULSO = c.mm; DISPARA_CLARA = c.dc;
  PRES_LOW = c.pl; CLAR_LOW = c.cl; F_PRES_MS = c.fPres; T_ATASCO_MS = c.tAtasco; VEL_BAJA_PCT = c.velBaja;
}
void calGuardar() { Cal c; calTomar(c); dbc.putBytes("c", &c, sizeof(c)); dbc.putUInt("deb", ENC_DEB_US); dbc.putUInt("vrx", (uint32_t)(VENT_RX * 10 + 0.5f)); dbc.putUInt("rxm", RX_MIN_MS); }
void calCargar() {
  calTomar(calFab);
  dbc.begin("ct03cal", false);
  ENC_DEB_US = dbc.getUInt("deb", 25000);
  VENT_RX = dbc.getUInt("vrx", 25) / 10.0f; RX_MIN_MS = dbc.getUInt("rxm", 5);
  Cal c;
  if (dbc.getBytesLength("c") == sizeof(c)) { dbc.getBytes("c", &c, sizeof(c)); if (c.ver == CAL_VER) calAplicar(c); }
}
float motorH()  { return (H.motorS + tMotorAcc / 1000) / 3600.0; }
float metros()  { noInterrupts(); long p = pulsos; interrupts(); return (H.pulsosTot + (p - pulsosGuardados)) * MM_POR_PULSO / 1000.0; }
bool horaOK()   { return time(nullptr) > 1700000000; }
float valorTarea(int i) {                         // uso acumulado desde el ultimo mantenimiento
  switch (PLAN[i].tipo) {
    case 0: return motorH() - H.base[i] / 3600.0;
    case 1: return metros() - H.base[i] * MM_POR_PULSO / 1000.0;
    case 2: return (float)(H.ciclos - H.base[i]);
    default: return (horaOK() && H.base[i]) ? (time(nullptr) - (time_t)H.base[i]) / 86400.0 : -1;   // -1 = sin registro
  }
}
float pctTarea(int i) { float v = valorTarea(i); return v < 0 ? -1 : v / PLAN[i].intervalo * 100.0; }

// ---------- Historial CSV ----------
void logCSV(const char* evento, const char* detalle) {
  File f = LittleFS.open("/hist.csv", FILE_APPEND);
  if (!f) return;
  if (f.size() > 300000) {
    f.close(); LittleFS.remove("/hist_old.csv"); LittleFS.rename("/hist.csv", "/hist_old.csv");
    f = LittleFS.open("/hist.csv", FILE_APPEND); if (!f) return;
  }
  if (f.size() == 0) f.println("fecha_hora,segundos_encendido,evento,detalle");
  char fh[24] = "sin_hora";
  if (horaOK()) { time_t t = time(nullptr); struct tm tmv; localtime_r(&t, &tmv); strftime(fh, sizeof(fh), "%Y-%m-%d %H:%M:%S", &tmv); }
  f.printf("%s,%lu,%s,%s\n", fh, millis() / 1000, evento, detalle);
  f.close();
}

// ---------- Utilidades de proceso ----------
struct Evento { int n; char tipo; unsigned long ms; };
Evento ev[12]; int nEv = 0, iEv = 0;
void logEv(int n, char tipo) { ev[iEv] = Evento{n, tipo, millis()}; iEv = (iEv + 1) % 12; if (nEv < 12) nEv++; }

bool leer(int p, bool actLow) { return digitalRead(p) == (actLow ? LOW : HIGH); }
void motor(bool on) {
  if (RELE_OPEN_DRAIN) digitalWrite(P_MOTOR, on ? LOW : HIGH);
  else                 digitalWrite(P_MOTOR, on ? HIGH : LOW);
  digitalWrite(P_LED, on);
}
void aleta(bool on) {
  if (on && !solOn) { aletaT[iAl] = millis(); iAl = (iAl + 1) % 40; }
  digitalWrite(P_SOL, on); solOn = on; if (on) tSol = millis();
}
int ciclosMin() { int n = 0; for (int i = 0; i < 40; i++) if (aletaT[i] && millis() - aletaT[i] < 60000) n++; return n; }

void arrancar(const char* origen) {
  if (marcha) return;
  if (enFalla) { H.fallaS += (millis() - tFalla) / 1000; enFalla = false; }
  marcha = true; paroRemoto = false;
  noInterrupts(); pAtasco = pulsos; interrupts(); tAtasco = tArranque = millis();
  H.arranques++; logCSV("ARRANQUE", origen); Serial.printf("MARCHA (%s)\n", origen);
}
// causa: 0 operador (PARO/serie) · 1 emergencia/cadena de paro · 2 HMI · 3 falla
void parar(const char* origen, int causa) {
  if (!marcha) return;
  marcha = false; nCola = 0; nPend = 0;
  H.paros++;
  if (causa == 1) H.pEmerg++; else if (causa == 2) H.pHmi++; else if (causa == 3) { H.pFalla++; enFalla = true; tFalla = millis(); } else H.pOper++;
  logCSV("PARO", origen); guardarDB(); Serial.printf("PARO (%s)\n", origen);
}

// ---------- Motor de alarmas ----------
void setAlarma(int i, bool activa) {
  Alarma& a = AL[i];
  if (activa && !a.activa) {
    a.activa = true; a.ack = false; a.tCambio = millis();
    if (i != A_HORA) H.alarmas++;
    logCSV("ALARMA_ACTIVA", ALM_TXT[i]);
  } else if (!activa && a.activa) {
    a.activa = false; a.tCambio = millis();
    logCSV("ALARMA_NORMAL", ALM_TXT[i]);
  }
}
void evaluarAlarmas() {
  setAlarma(A_EMERG, paroActivo);
  bool vb = marcha && millis() - tArranque > T_ARRANQUE_MS && H.velNom > 0 && velMms < H.velNom * VEL_BAJA_PCT / 100.0;
  setAlarma(A_VELBAJA, vb);
  if (marcha && presFilt) { if (!tPresOnCont) tPresOnCont = millis(); } else tPresOnCont = 0;
  setAlarma(A_PRESBLOQ, tPresOnCont && millis() - tPresOnCont > T_PRES_BLOQ);
  if (marcha && !presFilt && leer(P_CLAR, CLAR_LOW)) { if (!tIrSinPiedra) tIrSinPiedra = millis(); } else tIrSinPiedra = 0;
  setAlarma(A_IRSAT, tIrSinPiedra && millis() - tIrSinPiedra > T_IR_SAT);
  setAlarma(A_DUTY, ciclosMin() > ALETA_MAX_MIN);
  setAlarma(A_COLA, nCola >= 10);
  bool venc = false, prox = false;
  for (int i = 0; i < NT; i++) { float pc = pctTarea(i); if (pc >= 100) venc = true; else if (pc >= 90) prox = true; }
  setAlarma(A_MVENC, venc); setAlarma(A_MPROX, prox && !venc);
  if (marcha && millis() - tArranque > T_ARRANQUE_MS && velMms > 1) {
    unsigned long mn = 0xFFFFFFFF, mx = 0;
    for (int i = 0; i < 8; i++) { unsigned long d = encHist[i]; if (!d) continue; if (d < mn) mn = d; if (d > mx) mx = d; }
    encJit = (mx && mn != 0xFFFFFFFF) ? (mx - mn) * 100.0 / mx : 0;
  } else encJit = 0;
  setAlarma(A_ENCJIT, encJit > ENC_JIT_MAX);
  setAlarma(A_HORA, !horaOK());
}

// ---------- Tendencias (10 min, una muestra cada 5 s) ----------
uint16_t tendVel[120]; uint8_t tendPie[120]; int iT = 0; unsigned long tTend = 0; int piedrasT = 0;

// ---------- Diagnostico ----------
uint8_t muestra[200]; int iMu = 0; unsigned long tMu = 0;   // 4 s
uint32_t cambios[5] = {0, 0, 0, 0, 0}; unsigned long tCambio[5] = {0, 0, 0, 0, 0};
uint8_t estAnt = 0;
unsigned long tPresOn = 0, presDurMs = 0; long pPresOn = 0, presDurP = 0;
unsigned long loopMax = 0, loopMaxPub = 0, tLoopMax = 0;
uint8_t leerBits() {
  return (digitalRead(P_ENC) == LOW) | (leer(P_PRES, PRES_LOW) << 1) | (leer(P_CLAR, CLAR_LOW) << 2) |
         ((digitalRead(P_MARCHA) == LOW) << 3) | ((digitalRead(P_PARO) == HIGH) << 4) | (marcha << 5) | (solOn << 6);
}

// ---------- Servidor ----------
WebServer server(80);
char J[6144];                                 // buffer de respuestas JSON

void enviarJ() { server.sendHeader("Cache-Control", "no-store"); server.send(200, "application/json", J); }
void hPagina() { server.send_P(200, "text/html", MODO_PLC ? HMI_PLC_HTML : HMI_HTML); }

void hEstado() {
  noInterrupts(); long p = pulsos; interrupts();
  int k = snprintf(J, sizeof(J),
    "{\"run\":{\"marcha\":%d,\"paro\":%d,\"remoto\":%d,\"falla\":%d,\"pres\":%d,\"clar\":%d,\"aleta\":%d,\"pulsos\":%ld,"
    "\"vel\":%.1f,\"velNom\":%.1f,\"cola\":%d,\"uptime\":%lu,\"hora\":%d,\"dist\":%.1f,\"taleta\":%lu},"
    "\"ses\":{\"tot\":%d,\"min\":%d,\"gan\":%d,\"alz\":%d},"
    "\"h\":{\"motorH\":%.3f,\"metros\":%.1f,\"ciclos\":%lu,\"arr\":%lu,\"paros\":%lu,\"alarmas\":%lu,\"pie\":%lu,\"min\":%lu,\"gan\":%lu,"
    "\"pEmerg\":%lu,\"pOper\":%lu,\"pHmi\":%lu,\"pFalla\":%lu,\"fallaS\":%lu},"
    "\"comp\":{\"duty\":%d,\"jit\":%.0f,\"presHace\":%lu,\"irHace\":%lu,\"encHace\":%lu,\"dutyMax\":%d},",
    (int)marcha, (int)paroActivo, (int)paroRemoto, (int)enFalla, (int)presFilt, (int)leer(P_CLAR, CLAR_LOW), (int)solOn, p,
    velMms / 10.0, H.velNom / 10.0, nCola, millis() / 1000, (int)horaOK(), DIST_PULSOS, T_ALETA_MS,
    totales, mineral, ganga, aletazos,
    motorH(), metros(), (unsigned long)H.ciclos, (unsigned long)H.arranques, (unsigned long)H.paros, (unsigned long)H.alarmas,
    (unsigned long)H.piedras, (unsigned long)H.mineral, (unsigned long)H.ganga,
    (unsigned long)H.pEmerg, (unsigned long)H.pOper, (unsigned long)H.pHmi, (unsigned long)H.pFalla,
    (unsigned long)(H.fallaS + (enFalla ? (millis() - tFalla) / 1000 : 0)),
    ciclosMin(), encJit, (millis() - tCambio[1]) / 1000, (millis() - tCambio[2]) / 1000, (millis() - tCambio[0]) / 1000, ALETA_MAX_MIN);
  k += snprintf(J + k, sizeof(J) - k, "\"al\":[");
  for (int i = 0; i < NA; i++)
    k += snprintf(J + k, sizeof(J) - k, "%s[%d,%d,%lu]", i ? "," : "", (int)AL[i].activa, (int)AL[i].ack, (millis() - AL[i].tCambio) / 1000);
  k += snprintf(J + k, sizeof(J) - k, "],\"mt\":[");
  for (int i = 0; i < NT; i++)
    k += snprintf(J + k, sizeof(J) - k, "%s[%.1f,%.2f,%.0f]", i ? "," : "", pctTarea(i), valorTarea(i), PLAN[i].intervalo);
  k += snprintf(J + k, sizeof(J) - k, "],\"ev\":[");
  for (int j = 0; j < nEv && k < (int)sizeof(J) - 80; j++) {
    int idx = (iEv - 1 - j + 12) % 12;
    k += snprintf(J + k, sizeof(J) - k, "%s[%d,\"%c\",%lu]", j ? "," : "", ev[idx].n, ev[idx].tipo, (millis() - ev[idx].ms) / 1000);
  }
  snprintf(J + k, sizeof(J) - k, "]}");
  enviarJ();
}
void hTend() {
  int k = snprintf(J, sizeof(J), "{\"v\":[");
  for (int j = 0; j < 120; j++) k += snprintf(J + k, sizeof(J) - k, "%s%u", j ? "," : "", (unsigned)tendVel[(iT + j) % 120]);
  k += snprintf(J + k, sizeof(J) - k, "],\"r\":[");
  for (int j = 0; j < 120; j++) k += snprintf(J + k, sizeof(J) - k, "%s%u", j ? "," : "", (unsigned)tendPie[(iT + j) % 120]);
  snprintf(J + k, sizeof(J) - k, "]}");
  enviarJ();
}
void hDiag() {
  noInterrupts(); long p = pulsos; unsigned long dt = encDtUs; interrupts();
  int k = snprintf(J, sizeof(J),
    "{\"pin\":{\"enc\":%d,\"pres\":%d,\"clar\":%d,\"marcha\":%d,\"paro\":%d,\"motor\":%d,\"sol\":%d},"
    "\"cambios\":[%lu,%lu,%lu,%lu,%lu],\"hace\":[%lu,%lu,%lu,%lu,%lu],"
    "\"pulsos\":%ld,\"encMs\":%.1f,\"encHz\":%.2f,\"presMs\":%lu,\"presP\":%ld,"
    "\"heap\":%u,\"clientes\":%d,\"loopMs\":%lu,\"uptime\":%lu,\"marcha\":%d,\"paro\":%d,\"falla\":%d,\"s\":\"",
    digitalRead(P_ENC), digitalRead(P_PRES), digitalRead(P_CLAR), digitalRead(P_MARCHA), digitalRead(P_PARO),
    (int)marcha, (int)solOn,
    (unsigned long)cambios[0], (unsigned long)cambios[1], (unsigned long)cambios[2], (unsigned long)cambios[3], (unsigned long)cambios[4],
    (millis() - tCambio[0]) / 100, (millis() - tCambio[1]) / 100, (millis() - tCambio[2]) / 100, (millis() - tCambio[3]) / 100, (millis() - tCambio[4]) / 100,
    p, dt / 1000.0, (dt > 0 && micros() - tUltPulso < 2000000) ? 1e6 / dt : 0.0, presDurMs, presDurP,
    (unsigned)ESP.getFreeHeap(), (int)WiFi.softAPgetStationNum(), loopMaxPub, millis() / 1000, (int)marcha, (int)paroActivo, (int)enFalla);
  for (int j = 0; j < 200 && k < (int)sizeof(J) - 6; j++) k += snprintf(J + k, sizeof(J) - k, "%02x", muestra[(iMu + j) % 200]);
  snprintf(J + k, sizeof(J) - k, "\"}");
  enviarJ();
}
void ok() { server.send(200, "text/plain", "ok"); }
bool claveOK() {
  if (server.arg("k") == CLAVE_OPER) return true;
  server.send(403, "text/plain", "Clave de operador incorrecta"); return false;
}
void hParo()  { paroRemoto = true; parar("HMI", 2); ok(); }
void hReset() { totales = mineral = ganga = aletazos = 0; nEv = iEv = 0; logCSV("RESET_CONTADORES_SESION", "HMI"); ok(); }
void hHora() {
  if (server.hasArg("t")) {
    bool antes = horaOK();
    struct timeval tv = { (time_t)server.arg("t").toInt(), 0 }; settimeofday(&tv, nullptr);
    if (!antes) logCSV("HORA_SINCRONIZADA", "celular");
  }
  ok();
}
void hAck() {                                   // ?i=n reconoce una alarma; sin i, todas
  int i = server.hasArg("i") ? server.arg("i").toInt() : -1;
  for (int j = 0; j < NA; j++) if ((i < 0 || i == j) && !AL[j].ack) { AL[j].ack = true; logCSV("ALARMA_RECONOCIDA", ALM_TXT[j]); }
  ok();
}
void hMant() {                                  // ?i=tarea&r=responsable
  int i = server.hasArg("i") ? server.arg("i").toInt() : -1;
  if (i < 0 || i >= NT) { ok(); return; }
  guardarDB();
  switch (PLAN[i].tipo) {
    case 0: H.base[i] = H.motorS; break;
    case 1: H.base[i] = H.pulsosTot; break;
    case 2: H.base[i] = H.ciclos; break;
    default: H.base[i] = horaOK() ? (uint32_t)time(nullptr) : 0; break;
  }
  guardarDB();
  String r = server.hasArg("r") ? server.arg("r") : String("-");
  char d[72]; snprintf(d, sizeof(d), "tarea %d / %s", i, r.c_str());
  for (char* c = d; *c; c++) if (*c == ',' || *c == '\n') *c = ' ';      // no romper el CSV
  logCSV("MANTENIMIENTO_REALIZADO", d); ok();
}
void hNominal() {                               // aprende la velocidad actual como nominal
  if (!claveOK()) return;
  if (marcha && velMms > 1) { H.velNom = velMms; guardarDB(); char d[32]; snprintf(d, sizeof(d), "%.1f cm/s", velMms / 10.0); logCSV("VELOCIDAD_NOMINAL", d); }
  ok();
}
void hMarcha() {                                // MARCHA / REANUDAR desde la HMI
  if (!claveOK()) return;
  if (paroActivo) { server.send(409, "text/plain", "Cadena de paro abierta: libere el PARO y la seta antes de reanudar"); return; }
  if (AL[A_ATASCO].activa && !AL[A_ATASCO].ack) { server.send(409, "text/plain", "Reconozca la alarma de atasco y revise la banda antes de reanudar"); return; }
  arrancar("HMI"); ok();
}
void hCal() {                                   // GET: valores y ayudas en vivo
  noInterrupts(); long p = pulsos; interrupts();
  snprintf(J, sizeof(J),
    "{\"vrx\":%.1f,\"rxm\":%lu,\"rxUlt\":%lu,\"rxRes\":\"%c\",\"deb\":%lu,\"dist\":%.1f,\"tal\":%lu,\"mm\":%.2f,\"dc\":%d,\"pl\":%d,\"cl\":%d,\"fp\":%lu,\"ta\":%lu,\"vb\":%.0f,"
    "\"velNom\":%.1f,\"vel\":%.1f,\"p\":%ld,\"encOn\":%d,\"encN\":%ld,\"dsal\":%.1f,\"presMs\":%lu,\"presP\":%ld,"
    "\"pres\":%d,\"rx\":%d,\"marcha\":%d,\"fab\":{\"dist\":%.1f,\"tal\":%u,\"mm\":%.2f,\"fp\":%u,\"ta\":%u,\"vb\":%u}}",
    VENT_RX, RX_MIN_MS, rxUltMs, rxUltRes, ENC_DEB_US / 1000, DIST_PULSOS, T_ALETA_MS, MM_POR_PULSO, (int)DISPARA_CLARA, (int)PRES_LOW, (int)CLAR_LOW, F_PRES_MS, T_ATASCO_MS, VEL_BAJA_PCT,
    H.velNom / 10.0, velMms / 10.0, p, (int)encCal, encCal ? p - encIni : 0L, pSalida < 0 ? -1.0f : posEnc() - pSalida, presDurMs, presDurP,
    (int)presFilt, (int)leer(P_CLAR, CLAR_LOW), (int)marcha,
    calFab.dist, calFab.tAleta, calFab.mm, calFab.fPres, calFab.tAtasco, calFab.velBaja);
  enviarJ();
}
void hCalSet() {                                // POST: guarda los parametros recibidos (validados)
  if (!claveOK()) return;
  char d[200]; int k = 0; d[0] = 0;
  auto num = [&](const char* n, float lo, float hi, float actual, float& x) -> bool {   // true si llega un valor nuevo valido
    if (!server.hasArg(n) || server.arg(n).length() == 0) return false;
    x = atof(server.arg(n).c_str());
    if (x < lo || x > hi) { k += snprintf(d + k, sizeof(d) - k, "%s fuera de rango; ", n); return false; }
    return x != actual;
  };
  float x;
  if (num("dist", 1, 500, DIST_PULSOS, x))     { DIST_PULSOS = roundf(x * 10) / 10; k += snprintf(d + k, sizeof(d) - k, "dist=%.1f ", DIST_PULSOS); }
  if (num("tal", 50, 2000, T_ALETA_MS, x))     { T_ALETA_MS = (unsigned long)x;   k += snprintf(d + k, sizeof(d) - k, "aleta=%lums ", T_ALETA_MS); }
  if (num("mm", 1, 200, MM_POR_PULSO, x))      { MM_POR_PULSO = x;                k += snprintf(d + k, sizeof(d) - k, "mm/p=%.2f ", MM_POR_PULSO); }
  if (num("fp", 2, 200, F_PRES_MS, x))         { F_PRES_MS = (unsigned long)x;    k += snprintf(d + k, sizeof(d) - k, "filtro=%lums ", F_PRES_MS); }
  if (num("ta", 1000, 20000, T_ATASCO_MS, x))  { T_ATASCO_MS = (unsigned long)x;  k += snprintf(d + k, sizeof(d) - k, "atasco=%lums ", T_ATASCO_MS); }
  if (num("vb", 10, 95, VEL_BAJA_PCT, x))      { VEL_BAJA_PCT = x;                k += snprintf(d + k, sizeof(d) - k, "velbaja=%.0f%% ", VEL_BAJA_PCT); }
  if (num("vrx", 0, 20, VENT_RX, x))           { VENT_RX = roundf(x * 10) / 10;   k += snprintf(d + k, sizeof(d) - k, "ventanaRX=%.1f ", VENT_RX); }
  if (num("rxm", 0, 200, RX_MIN_MS, x))        { RX_MIN_MS = (unsigned long)x;    k += snprintf(d + k, sizeof(d) - k, "rxmin=%lums ", RX_MIN_MS); }
  if (num("deb", 1, 100, ENC_DEB_US / 1000.0f, x)) { ENC_DEB_US = (unsigned long)x * 1000; k += snprintf(d + k, sizeof(d) - k, "antirrebote=%lums ", ENC_DEB_US / 1000); }
  if (server.hasArg("dc")) { bool b = server.arg("dc") == "1"; if (b != DISPARA_CLARA) { DISPARA_CLARA = b; k += snprintf(d + k, sizeof(d) - k, b ? "aleta=ganga " : "aleta=mineral "); } }
  if (server.hasArg("pl")) { bool b = server.arg("pl") == "1"; if (b != PRES_LOW) { PRES_LOW = b; k += snprintf(d + k, sizeof(d) - k, b ? "pres=NPN " : "pres=PNP "); } }
  if (server.hasArg("cl")) { bool b = server.arg("cl") == "1"; if (b != CLAR_LOW) { CLAR_LOW = b; k += snprintf(d + k, sizeof(d) - k, b ? "rx=NPN " : "rx=PNP "); } }
  bool cambio = k > 0 && !strstr(d, "fuera de rango");
  if (k > 0) { calGuardar(); logCSV("CALIBRACION", d); }
  server.send(cambio || k == 0 ? 200 : 400, "text/plain", k ? d : "sin cambios");
}
void hCalFab() { if (!claveOK()) return; calAplicar(calFab); ENC_DEB_US = 25000; VENT_RX = 2.5; RX_MIN_MS = 5; calGuardar(); logCSV("CALIBRACION", "valores de fabrica"); ok(); }
void hCalEnc() {                                // asistente del encoder: a=ini / a=fin&mm=distancia medida / a=can
  if (!claveOK()) return;
  noInterrupts(); long p = pulsos; interrupts();
  String a = server.arg("a");
  if (a == "ini") { encIni = p; encCal = true; ok(); return; }
  if (a == "can") { encCal = false; ok(); return; }
  long n = p - encIni; float mm = atof(server.arg("mm").c_str());
  if (!encCal || n < 5 || mm < 10) { server.send(409, "text/plain", "Se necesitan al menos 5 pulsos y una distancia valida"); return; }
  MM_POR_PULSO = mm / n; encCal = false; calGuardar();
  char d[48]; snprintf(d, sizeof(d), "mm/p=%.2f (%ld pulsos en %.0f mm)", MM_POR_PULSO, n, mm); logCSV("CALIBRACION", d);
  server.send(200, "text/plain", d);
}
void hCalDist() {                               // aprende la distancia haz -> aleta: la ultima piedra acaba de llegar a la aleta
  if (!claveOK()) return;
  float n = pSalida < 0 ? -1 : posEnc() - pSalida;
  if (n < 1 || n > 500) { server.send(409, "text/plain", "Primero haz pasar una piedra por el haz con la cinta en marcha"); return; }
  DIST_PULSOS = roundf(n * 10) / 10; calGuardar();
  char d[40]; snprintf(d, sizeof(d), "dist=%.1f (aprendida)", DIST_PULSOS); logCSV("CALIBRACION", d);
  server.send(200, "text/plain", d);
}
void hTest()      { aleta(true); logCSV("PRUEBA", "aleta desde HMI"); ok(); }
void hDiagReset() { for (int i = 0; i < 5; i++) cambios[i] = 0; ok(); }
void hCSV() {
  File f = LittleFS.open("/hist.csv", FILE_READ);
  if (!f) { server.send(200, "text/csv", "fecha_hora,segundos_encendido,evento,detalle\n"); return; }
  server.sendHeader("Content-Disposition", "attachment; filename=CT03_historial.csv");
  server.streamFile(f, "text/csv"); f.close();
}
void hUltimos() {
  File f = LittleFS.open("/hist.csv", FILE_READ);
  if (!f) { server.send(200, "text/plain", ""); return; }
  size_t n = f.size(), desde = n > 4000 ? n - 4000 : 0;
  f.seek(desde); String s = f.readString(); f.close();
  if (desde) { int c = s.indexOf('\n'); if (c >= 0) s = s.substring(c + 1); }
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/plain; charset=utf-8", s);
}

String limpio(const String& v, int maxLen);
// ---------- JUEGO "Humano vs Maquina XRT" ----------
const int RONDA = 10;                        // piedras por jugador
unsigned long T_APUESTA_MS = 20000;          // si la piedra apostada no se detecta en este tiempo, la apuesta se anula
struct Rank { char nom[18]; uint8_t pts; uint16_t seg; };
struct Juego {
  bool activo = false; uint32_t token = 0; char nom[18] = "";
  char apuestas[RONDA]; int nAp = 0, iAp = 0;    // cola de apuestas pendientes (FIFO)
  char pred[RONDA], real[RONDA]; int n = 0, pts = 0;
  unsigned long tIni = 0, tAct = 0, tAp = 0; uint32_t evId = 0; char evTxt[8] = ""; int lugar = 0; bool fin = false;
} G;
Rank RK[10]; int nRk = 0;
void cargarRanking() { if (db.getBytesLength("rk") == sizeof(RK)) { db.getBytes("rk", RK, sizeof(RK)); nRk = db.getInt("nrk", 0); } }
void guardarRanking() { db.putBytes("rk", RK, sizeof(RK)); db.putInt("nrk", nRk); }
int insertarRanking(const char* nom, int pts, int seg) {   // devuelve el puesto (1..10) o 0
  int pos = nRk;
  for (int i = 0; i < nRk; i++) if (pts > RK[i].pts || (pts == RK[i].pts && seg < RK[i].seg)) { pos = i; break; }
  if (pos >= 10) return 0;
  for (int i = (nRk < 10 ? nRk : 9); i > pos; i--) RK[i] = RK[i - 1];
  Rank r; memset(&r, 0, sizeof(r)); strncpy(r.nom, nom, sizeof(r.nom) - 1); r.pts = pts; r.seg = seg; RK[pos] = r;
  if (nRk < 10) nRk++;
  guardarRanking();
  return pos + 1;
}
void juegoPiedra(bool clara) {               // se llama cada vez que el sistema clasifica una piedra
  if (!G.activo || G.fin) return;
  char real = clara ? 'G' : 'M';
  G.evId++; G.tAct = millis();
  if (G.nAp == 0) { strcpy(G.evTxt, "SIN"); return; }     // piedra sin apuesta: no cuenta
  char p = G.apuestas[G.iAp]; G.iAp = (G.iAp + 1) % RONDA; G.nAp--;
  G.pred[G.n] = p; G.real[G.n] = real; bool okk = (p == real); if (okk) G.pts++; G.n++;
  strcpy(G.evTxt, okk ? "OK" : "NO");
  if (G.n >= RONDA) {
    G.fin = true; int seg = (millis() - G.tIni) / 1000;
    G.lugar = insertarRanking(G.nom, G.pts, seg);
    char d[48]; snprintf(d, sizeof(d), "%s %d/%d", G.nom, G.pts, RONDA); for (char* c = d; *c; c++) if (*c == ',') *c = ' ';
    logCSV("JUEGO_FIN", d);
  }
}
String jsonEsc(const char* t) { String r; for (const char* c = t; *c; c++) { if (*c == '"' || *c == '\\') r += '\\'; r += *c; } return r; }
void anularApuestas(const char* motivo);
void hJuego() {
  if (G.activo && !G.fin && millis() - G.tAct > 180000) { G.activo = false; logCSV("JUEGO_ABANDONADO", ""); }   // 3 min sin actividad
  if (G.activo && !G.fin && G.nAp > 0 && millis() - G.tAp > T_APUESTA_MS) anularApuestas("piedra no detectada");
  int k = snprintf(J, sizeof(J), "{\"activo\":%d,\"fin\":%d,\"nom\":\"%s\",\"n\":%d,\"pts\":%d,\"pend\":%d,\"ronda\":%d,\"ev\":%lu,\"evTxt\":\"%s\",\"lugar\":%d,\"seg\":%lu,\"res\":[",
                   (int)G.activo, (int)G.fin, jsonEsc(G.nom).c_str(), G.n, G.pts, G.nAp, RONDA, (unsigned long)G.evId, G.evTxt, G.lugar,
                   G.activo ? (millis() - G.tIni) / 1000 : 0);
  for (int i = 0; i < G.n; i++) k += snprintf(J + k, sizeof(J) - k, "%s\"%c%c\"", i ? "," : "", G.pred[i], G.real[i]);
  k += snprintf(J + k, sizeof(J) - k, "],\"rk\":[");
  for (int i = 0; i < nRk; i++) k += snprintf(J + k, sizeof(J) - k, "%s[\"%s\",%d,%d]", i ? "," : "", jsonEsc(RK[i].nom).c_str(), RK[i].pts, RK[i].seg);
  snprintf(J + k, sizeof(J) - k, "],\"marcha\":%d,\"mio\":%d}", (int)marcha, (int)(G.activo && server.hasArg("t") && server.arg("t").toInt() == (long)G.token));
  enviarJ();
}
void hJuegoInicio() {
  if (G.activo && !G.fin && millis() - G.tAct < 180000) { server.send(409, "text/plain", "ocupado"); return; }
  String nom = limpio(server.arg("n"), 16);
  if (nom.length() < 2) { server.send(400, "text/plain", "nombre"); return; }
  G = Juego(); G.activo = true; G.token = (esp_random() & 0x7FFFFFFF) | 1; strncpy(G.nom, nom.c_str(), sizeof(G.nom) - 1);
  G.tIni = G.tAct = millis();
  String wa = limpio(server.arg("w"), 25);
  if (wa.length() >= 6 && server.arg("ok") == "1") {          // registro para el sorteo (opcional, con autorizacion)
    File f = LittleFS.open("/leads.csv", FILE_APPEND);
    if (f) {
      if (f.size() == 0) f.println("fecha_hora,nombre,celular,interes");
      char fh[24] = "sin_hora";
      if (horaOK()) { time_t t = time(nullptr); struct tm tmv; localtime_r(&t, &tmv); strftime(fh, sizeof(fh), "%Y-%m-%d %H:%M:%S", &tmv); }
      f.printf("%s,%s,%s,%s\n", fh, nom.c_str(), wa.c_str(), "Juego Humano vs Maquina - sorteo"); f.close();
    }
  }
  logCSV("JUEGO_INICIO", nom.c_str());
  server.send(200, "text/plain", String(G.token));
}
bool tokenOK() { return G.activo && server.arg("t").toInt() == (long)G.token; }
void hJuegoApuesta() {
  if (!tokenOK() || G.fin) { server.send(403, "text/plain", "no"); return; }
  String p = server.arg("p");
  if ((p != "M" && p != "G") || G.n + G.nAp >= RONDA) { server.send(400, "text/plain", "no"); return; }
  G.apuestas[(G.iAp + G.nAp) % RONDA] = p.c_str()[0]; G.nAp++; G.tAct = G.tAp = millis();
  ok();
}
void anularApuestas(const char* motivo) {     // la piedra apostada no paso por el escaner: se puede volver a apostar
  if (G.nAp == 0) return;
  G.nAp = 0; G.evId++; strcpy(G.evTxt, "PERD"); G.tAct = millis();
  logCSV("JUEGO_APUESTA_ANULADA", motivo);
}
void hJuegoAnular() { if (!tokenOK()) { server.send(403, "text/plain", "no"); return; } anularApuestas("jugador"); ok(); }
void hJuegoFin() { if (tokenOK() || server.arg("k") == CLAVE_LEADS) { G.activo = false; } ok(); }
void hRankReset() { if (server.arg("k") == CLAVE_LEADS || server.arg("k") == CLAVE_OPER) { nRk = 0; memset(RK, 0, sizeof(RK)); guardarRanking(); logCSV("RANKING_REINICIADO", ""); ok(); } else server.send(403, "text/plain", "clave"); }

// ---------- App instalable, contacto y captacion de clientes ----------
void png(const uint8_t* d, size_t n) { server.sendHeader("Cache-Control", "max-age=86400"); server.send_P(200, "image/png", (const char*)d, n); }
void hManifest() {
  server.send(200, "application/manifest+json",
    "{\"name\":\"CT-03 HMI · Ingenio Minero Inteligente\",\"short_name\":\"CT-03 HMI\","
    "\"start_url\":\"/\",\"scope\":\"/\",\"display\":\"standalone\",\"orientation\":\"any\","
    "\"background_color\":\"#2b3238\",\"theme_color\":\"#2b3238\",\"lang\":\"es\","
    "\"icons\":[{\"src\":\"/icon-192.png\",\"sizes\":\"192x192\",\"type\":\"image/png\",\"purpose\":\"any maskable\"},"
    "{\"src\":\"/icon-512.png\",\"sizes\":\"512x512\",\"type\":\"image/png\",\"purpose\":\"any maskable\"}]}");
}
void hVcard() {
  server.sendHeader("Content-Disposition", "attachment; filename=Eber_Condori_NEWTEL.vcf");
  server.send(200, "text/vcard; charset=utf-8",
    "BEGIN:VCARD\r\nVERSION:3.0\r\nN:Condori Fernandez;Eber;;;\r\nFN:Eber Condori Fernández\r\nORG:NEWTEL\r\n"
    "TITLE:Autor · Clasificador CT-03 (Ingenio Minero Inteligente)\r\nTEL;TYPE=CELL,WHATSAPP:+591XXXXXXXX\r\n"
    "NOTE:Feria de Innovación Tecnológica 2026 · Automatización industrial\r\nEND:VCARD\r\n");
}
String limpio(const String& v, int maxLen) {          // sin comas ni saltos (CSV) y con largo limitado
  String r = v; r.replace(",", " "); r.replace("\n", " "); r.replace("\r", " "); r.replace("\"", "'");
  if ((int)r.length() > maxLen) r = r.substring(0, maxLen);
  r.trim(); return r;
}
void hLead() {
  String nom = limpio(server.arg("n"), 60), cel = limpio(server.arg("c"), 25), inte = limpio(server.arg("i"), 120);
  if (nom.length() < 2 || cel.length() < 6 || server.arg("ok") != "1") { server.send(400, "text/plain", "faltan datos"); return; }
  File f = LittleFS.open("/leads.csv", FILE_APPEND);
  if (!f) { server.send(500, "text/plain", "sin memoria"); return; }
  if (f.size() == 0) f.println("fecha_hora,nombre,celular,interes");
  char fh[24] = "sin_hora";
  if (horaOK()) { time_t t = time(nullptr); struct tm tmv; localtime_r(&t, &tmv); strftime(fh, sizeof(fh), "%Y-%m-%d %H:%M:%S", &tmv); }
  f.printf("%s,%s,%s,%s\n", fh, nom.c_str(), cel.c_str(), inte.c_str()); f.close();
  logCSV("CONTACTO_FERIA", "nuevo registro"); Serial.printf("Nuevo contacto: %s %s\n", nom.c_str(), cel.c_str());
  ok();
}
void hLeads() {
  if (server.arg("k") != CLAVE_LEADS) { server.send(403, "text/plain", "clave incorrecta"); return; }
  File f = LittleFS.open("/leads.csv", FILE_READ);
  if (!f) { server.send(200, "text/csv", "fecha_hora,nombre,celular,interes\n"); return; }
  server.sendHeader("Content-Disposition", "attachment; filename=contactos_feria_2026.csv");
  server.streamFile(f, "text/csv"); f.close();
}

// ---------- Base de datos: informacion, respaldo, restauracion, limpieza ----------
size_t tamArch(const char* n) { if (!LittleFS.exists(n)) return 0; File f = LittleFS.open(n, FILE_READ); if (!f) return 0; size_t t = f.size(); f.close(); return t; }
void hCSVold() {
  if (!LittleFS.exists("/hist_old.csv")) { server.send(404, "text/plain", "No hay historial anterior"); return; }
  File f = LittleFS.open("/hist_old.csv", FILE_READ);
  server.sendHeader("Content-Disposition", "attachment; filename=CT03_historial_anterior.csv");
  server.streamFile(f, "text/csv"); f.close();
}
void hDbInfo() {
  snprintf(J, sizeof(J),
    "{\"fsTot\":%u,\"fsUso\":%u,\"hist\":%u,\"histOld\":%u,\"leads\":%u,\"nvsLibre\":%u,\"hSize\":%u,\"ranking\":%d,\"ultResp\":%lu,\"hora\":%d}",
    (unsigned)LittleFS.totalBytes(), (unsigned)LittleFS.usedBytes(), (unsigned)tamArch("/hist.csv"), (unsigned)tamArch("/hist_old.csv"),
    (unsigned)tamArch("/leads.csv"), (unsigned)db.freeEntries(), (unsigned)sizeof(H), nRk, (unsigned long)db.getUInt("bk", 0), (int)horaOK());
  enviarJ();
}
void hexLinea(String& s, const char* tag, const void* p, size_t n) {
  char b[4]; s += tag; s += ","; s += String((unsigned long)n); s += ",";
  for (size_t i = 0; i < n; i++) { snprintf(b, sizeof(b), "%02x", ((const uint8_t*)p)[i]); s += b; }
  s += "\n";
}
void hRespaldo() {                              // descarga un respaldo completo (contadores, mantenimiento, calibracion, ranking)
  if (!claveOK()) return;
  guardarDB();
  Cal c; calTomar(c);
  char fh[24] = "sin_hora", l[120];
  if (horaOK()) { time_t t = time(nullptr); struct tm tmv; localtime_r(&t, &tmv); strftime(fh, sizeof(fh), "%Y-%m-%d %H:%M:%S", &tmv); db.putUInt("bk", (uint32_t)t); }
  String s = "CT03-RESPALDO v1\n";
  snprintf(l, sizeof(l), "# fecha %s\n# horas_motor %.2f  banda_m %.1f  ciclos_aleta %lu  piedras %lu\n", fh, motorH(), metros(), (unsigned long)H.ciclos, (unsigned long)H.piedras); s += l;
  snprintf(l, sizeof(l), "# dist %.1f  aleta_ms %lu  mm_pulso %.2f  ranking %d\n", DIST_PULSOS, T_ALETA_MS, MM_POR_PULSO, nRk); s += l;
  hexLinea(s, "H", &H, sizeof(H));
  hexLinea(s, "C", &c, sizeof(c));
  hexLinea(s, "R", RK, sizeof(RK));
  s += "N,"; s += String((unsigned long)nRk); s += "\nFIN\n";
  logCSV("RESPALDO_DESCARGADO", fh);
  server.sendHeader("Content-Disposition", "attachment; filename=CT03_respaldo.txt");
  server.send(200, "text/plain", s);
}
bool hexLeer(const String& txt, const char* tag, void* dst, size_t n) {   // busca "TAG,n,hex" y lo decodifica
  char cab[16]; snprintf(cab, sizeof(cab), "\n%s,%u,", tag, (unsigned)n);
  const char* t = txt.c_str(); const char* p = strstr(t, cab);
  if (!p) return false;
  p += strlen(cab);
  for (size_t i = 0; i < n; i++) {
    char h[3] = {p[2 * i], p[2 * i + 1], 0};
    if (!isxdigit((unsigned char)h[0]) || !isxdigit((unsigned char)h[1])) return false;
    ((uint8_t*)dst)[i] = (uint8_t)strtoul(h, nullptr, 16);
  }
  return true;
}
void hRestaurar() {                             // POST k + d (texto del respaldo)
  if (!claveOK()) return;
  if (marcha) { server.send(409, "text/plain", "Detenga la cinta antes de restaurar"); return; }
  String txt = server.arg("d"); txt.replace("\r", "");
  if (strncmp(txt.c_str(), "CT03-RESPALDO v1", 16) != 0) { server.send(400, "text/plain", "El archivo no es un respaldo del CT-03"); return; }
  Hist h; Cal c; Rank rk[10];
  if (!hexLeer(txt, "H", &h, sizeof(h))) { server.send(400, "text/plain", "Respaldo incompatible (contadores): version distinta del programa"); return; }
  if (!hexLeer(txt, "C", &c, sizeof(c)) || c.ver != CAL_VER) { server.send(400, "text/plain", "Respaldo incompatible (calibracion)"); return; }
  bool hayRk = hexLeer(txt, "R", rk, sizeof(rk));
  noInterrupts(); pulsosGuardados = pulsos; interrupts(); tMotorAcc = 0;
  H = h; db.putBytes("h", &H, sizeof(H));
  calAplicar(c); calGuardar();
  if (hayRk) { const char* q = strstr(txt.c_str(), "\nN,"); int n = q ? atoi(q + 3) : 0; if (n >= 0 && n <= 10) { memcpy(RK, rk, sizeof(RK)); nRk = n; guardarRanking(); } }
  logCSV("RESPALDO_RESTAURADO", hayRk ? "contadores calibracion ranking" : "contadores calibracion");
  server.send(200, "text/plain", "Respaldo restaurado");
}
void hBorrarHist() {
  if (!claveOK()) return;
  LittleFS.remove("/hist.csv"); LittleFS.remove("/hist_old.csv");
  logCSV("HISTORIAL_VACIADO", "HMI"); ok();
}
void hReiniciarDB() {                           // pide confirmacion escrita "BORRAR"
  if (!claveOK()) return;
  if (server.arg("c") != "BORRAR") { server.send(400, "text/plain", "Falta la confirmacion"); return; }
  if (marcha) { server.send(409, "text/plain", "Detenga la cinta antes de reiniciar"); return; }
  float vn = H.velNom; memset(&H, 0, sizeof(H)); H.velNom = vn;
  noInterrupts(); pulsosGuardados = pulsos; interrupts(); tMotorAcc = 0;
  db.putBytes("h", &H, sizeof(H));
  logCSV("CONTADORES_HISTORICOS_REINICIADOS", "HMI"); ok();
}


// =====================================================================
//  MODBUS RTU MAESTRO -> PLC T100MD (Rev. B)
//  El PLC publica en su memoria DM (ver Fn #7 ESTADO del programa del PLC):
//   DM[99]=801 firma · DM[1] distancia haz->aleta (pulsos) · DM[100] estado · DM[101..104] contadores
//   DM[105] alarmas · DM[106] velocidad (pulsos/s) · DM[107]=INPUT[1] · DM[108]=OUTPUT[1] · DM[109]=RELAY[1] · DM[110] largo roca
//   Rev F (firma 802): DM[112] posicion de la banda CT-03 (pulsos, 0..32767 y vuelve a 0) · DM[113] posicion al salir la ultima roca del haz
// =====================================================================
int16_t plcDM[14];             // DM[100..113]
char plcRev = 0;               // 'E' (firma 801) o 'F' (firma 802: publica la posicion del encoder)
int32_t posAcc = 0;            // posicion CT-03 acumulada (pulsos) a partir de DM[112]
int16_t posAnt = -1, salAnt = -1; bool haySal = false;
bool encOnP = false; int32_t encIniP = 0;   // asistente del encoder (modo PLC)
char ultCla = '-';             // ultima roca: M mineral · G ganga
uint8_t plcAw = 0;             // advertencias del ESP32: 1 CT-03 sin pulsos (atasco) · 2 velocidad baja
float plcVnom = 0, plcVf = 0;  // velocidad nominal y filtrada (mm/s)
void plcCalGuardar() { dbc.putFloat("pmm", MM_POR_PULSO); dbc.putFloat("pvn", plcVnom); dbc.putUInt("pta", T_ATASCO_MS); dbc.putFloat("pvb", VEL_BAJA_PCT); }
void plcCalCargar()  { MM_POR_PULSO = dbc.getFloat("pmm", 27.0); plcVnom = dbc.getFloat("pvn", 0); T_ATASCO_MS = dbc.getUInt("pta", 3000); VEL_BAJA_PCT = dbc.getFloat("pvb", 70); }
int16_t plcDM1 = 0;
bool plcOk = false; int plcBase = -1; uint32_t plcBaud = 0; uint8_t iBaud = 0;
unsigned long plcUlt = 0, plcErr = 0, plcLeidas = 0, tPlc = 0;
uint8_t manCmd = 0;            // ordenes manuales: 1 CT-03 · 2 AV-01 · 4 zaranda · 8 CT-01
bool aletaPend = false;        // pulso de aleta pedido desde la HMI
uint16_t manVida = 0;          // senal de vida para el PLC (DM[121])
int32_t manCorte = -1;         // ultimo contador de cortes visto (DM[111]); se confirma en DM[122]
uint16_t crc16(const uint8_t* b, int n) {
  uint16_t c = 0xFFFF;
  for (int i = 0; i < n; i++) { c ^= b[i]; for (int k = 0; k < 8; k++) c = (c & 1) ? (c >> 1) ^ 0xA001 : c >> 1; }
  return c;
}
uint8_t rxUlt[16]; int rxN = 0;                       // ultimos bytes recibidos (diagnostico)
char plcDiag[120] = "buscando el PLC...";              // ultimo intento
char plcDiagResp[120] = "el PLC todavia no respondio nada";  // ultima vez que hubo respuesta
const int BASES[] = {0, 1, 1000, 1001, 4096, 4097};   // posibles direcciones Modbus de DM[1] (se prueba DM[99])
uint8_t iProbe = 0;
int mbTx(uint8_t* q, int n, uint8_t* r, int esp) {     // envia q (sin CRC), recibe esp bytes; devuelve bytes leidos
  uint16_t c = crc16(q, n); q[n] = c & 0xFF; q[n + 1] = c >> 8;
  while (Serial2.available()) Serial2.read();
  digitalWrite(P_485_DE, HIGH); Serial2.write(q, n + 2); Serial2.flush(); digitalWrite(P_485_DE, LOW);
  int k = 0; unsigned long t0 = millis();
  while (k < esp && millis() - t0 < 150) { if (Serial2.available()) { r[k++] = Serial2.read(); t0 = millis(); } }
  if (k == 0) { delay(5); while (Serial2.available() && k < esp) r[k++] = Serial2.read(); }
  rxN = k < 16 ? k : 16; memcpy(rxUlt, r, rxN);
  return k;
}
bool mbLeer(uint16_t dir, uint8_t n, int16_t* out) {   // funcion 03: holding registers
  uint8_t q[8] = {PLC_ID, 3, (uint8_t)(dir >> 8), (uint8_t)dir, 0, n}, r[64];
  int esp = 5 + 2 * n, k = mbTx(q, 6, r, esp);
  if (k != esp || r[0] != PLC_ID || r[1] != 3 || r[2] != 2 * n) return false;
  uint16_t c = crc16(r, esp - 2); if (r[esp - 2] != (c & 0xFF) || r[esp - 1] != (c >> 8)) return false;
  for (int i = 0; i < n; i++) out[i] = (int16_t)((r[3 + 2 * i] << 8) | r[4 + 2 * i]);
  return true;
}
bool mbEscribir(uint16_t dir, int16_t v) {             // funcion 06: escribe un registro
  uint8_t q[8] = {PLC_ID, 6, (uint8_t)(dir >> 8), (uint8_t)dir, (uint8_t)((uint16_t)v >> 8), (uint8_t)v}, r[8];
  return mbTx(q, 6, r, 8) == 8 && r[1] == 6;
}
int dmDir(int n) { return n - 1 + plcBase; }            // direccion Modbus de DM[n]
void plcContar();                                       // definida mas abajo
void plcPoll() {
  if (millis() - tPlc < 500) return; tPlc = millis();
  if (plcBase < 0) {                                     // buscar velocidad y mapeo de DM (firma 801 en DM[99])
    const int nB = sizeof(BASES) / sizeof(BASES[0]), nV = sizeof(BAUDS) / sizeof(BAUDS[0]);
    iBaud = (iProbe / nB) % nV; int b = BASES[iProbe % nB];
    Serial2.updateBaudRate(BAUDS[iBaud]);
    int16_t a = 0; bool ok = mbLeer(98 + b, 1, &a);
    unsigned long bd = (unsigned long)BAUDS[iBaud];
    if (ok && (a == 801 || a == 802)) {
      plcBase = b; plcBaud = BAUDS[iBaud]; plcRev = a == 802 ? 'F' : 'E'; posAnt = -1; salAnt = -1;
      snprintf(plcDiag, sizeof(plcDiag), "PLC encontrado (programa Rev %c): %lu bd, DM[1] = direccion %d", plcRev, bd, b);
      Serial.println(plcDiag); logCSV("PLC_CONECTADO", "RS-485"); return;
    }
    if (ok) snprintf(plcDiag, sizeof(plcDiag), "%lu bd, dir %d: el PLC responde con %d (no es la firma 801)", bd, 98 + b, a);
    else if (rxN == 0) snprintf(plcDiag, sizeof(plcDiag), "%lu bd, dir %d: sin respuesta", bd, 98 + b);
    else if (rxN >= 3 && (rxUlt[1] & 0x80)) snprintf(plcDiag, sizeof(plcDiag), "%lu bd, dir %d: el PLC responde con error %d (direccion no valida)", bd, 98 + b, rxUlt[2]);
    else { int L = snprintf(plcDiag, sizeof(plcDiag), "%lu bd, dir %d: llegan %d bytes:", bd, 98 + b, rxN);
           for (int i = 0; i < rxN && L < (int)sizeof(plcDiag) - 4; i++) L += snprintf(plcDiag + L, sizeof(plcDiag) - L, " %02X", rxUlt[i]); }
    if (ok || rxN > 0) strncpy(plcDiagResp, plcDiag, sizeof(plcDiagResp) - 1);
    Serial.println(plcDiag);
    iProbe = (iProbe + 1) % (nB * nV); plcErr++; plcOk = false;
    return;
  }
  int16_t d1;
  if (mbLeer(dmDir(100), 14, plcDM) && mbLeer(dmDir(1), 1, &d1)) {
    plcDM1 = d1; plcOk = true; plcUlt = millis(); plcLeidas++;
    plcContar();
    if (plcDM[11] != manCorte) { manCorte = plcDM[11]; manCmd = 0; aletaPend = false; }   // hubo corte: ordenes borradas
    if (plcDM[0] == 5 && (plcDM[9] & (1 << 9))) {       // MANUAL habilitado (MAN_ON): ordenes + vida + confirmacion
      uint16_t c = manCmd | (aletaPend ? 16 : 0);
      if (mbEscribir(dmDir(120), c) && mbEscribir(dmDir(121), ++manVida) && mbEscribir(dmDir(122), (int16_t)manCorte)) aletaPend = false;
    } else { manCmd = 0; aletaPend = false; }           // fuera de manual: nada queda pedido
  }
  else { plcErr++; if (millis() - plcUlt > 3000) { if (plcOk) logCSV("PLC_SIN_RESPUESTA", "RS-485"); plcOk = false; plcBase = -1; } }
}
void hPlc() {
  char j[1000];
  int32_t ds = (plcRev == 'F' && haySal) ? ((plcDM[12] - plcDM[13]) & 0x7FFF) : -1;
  int L = snprintf(j, sizeof(j),
    "{\"modo\":%d,\"ok\":%d,\"baud\":%lu,\"base\":%d,\"edad\":%lu,\"err\":%lu,\"lec\":%lu,\"dm1\":%d,"
    "\"st\":%d,\"tot\":%d,\"min\":%d,\"gan\":%d,\"met\":%d,\"alm\":%d,\"vel\":%d,\"inp\":%d,\"out\":%d,\"rel\":%d,\"lar\":%d,\"cmd\":%d,\"diag\":\"%s\",\"resp\":\"%s\"}",
    MODO_PLC, plcOk, (unsigned long)plcBaud, plcBase, plcOk ? millis() - plcUlt : 0UL, plcErr, plcLeidas, plcDM1,
    plcDM[0], plcDM[1], plcDM[2], plcDM[3], plcDM[4], plcDM[5], plcDM[6], (uint16_t)plcDM[7], (uint16_t)plcDM[8], (uint16_t)plcDM[9], plcDM[10], manCmd, plcDiag, plcDiagResp);
  snprintf(j + L - 1, sizeof(j) - L + 1,
    ",\"rev\":\"%c\",\"mm\":%.2f,\"vnom\":%.0f,\"vf\":%.0f,\"ta\":%lu,\"vb\":%.0f,\"aw\":%d,\"enc\":%d,\"encN\":%ld,\"dsal\":%ld,\"ult\":\"%c\",\"pos\":%ld}",
    plcRev ? plcRev : '-', MM_POR_PULSO, plcVnom, plcVf, T_ATASCO_MS, VEL_BAJA_PCT, plcAw, (int)encOnP, (long)(posAcc - encIniP), (long)ds, ultCla, (long)posAcc);
  server.sendHeader("Cache-Control", "no-store"); server.send(200, "application/json", j);
}
const char* PLC_EST[] = {"PARADA", "ARRANCANDO", "EN MARCHA", "VACIANDO", "FALLA", "MANUAL"};
const char* PLC_ALM[] = {"SETA", "PULL-CORD", "METAL", "TK-2 LLENA"};
void plcContar() {                                     // uso de CT-03 para mantenimiento + eventos al historial
  static unsigned long tAnt = 0, msAcc = 0, tSave = 0; static float pAcc = 0;
  static int16_t outAnt = 0, almAnt = 0, stAnt = -1;
  unsigned long now = millis(), dt = tAnt ? now - tAnt : 0; tAnt = now; if (dt > 3000) dt = 0;
  int16_t out = plcDM[8], alm = plcDM[5], st = plcDM[0];
  static int16_t minAnt = -1, ganAnt = -1; static unsigned long tSinP = 0, tOn = 0; static uint8_t awAnt = 0;
  if (plcRev == 'F') {                                  // posicion exacta desde el PLC (DM[112], 15 bits)
    int16_t p = plcDM[12] & 0x7FFF, dp = 0;
    if (posAnt >= 0) { dp = (p - posAnt) & 0x7FFF; if (dp > 2000) dp = 0; }   // salto raro (reinicio del PLC): se ignora
    posAnt = p; posAcc += dp; H.pulsosTot += dp;
    if (salAnt >= 0 && plcDM[13] != salAnt) haySal = true; salAnt = plcDM[13];
  }
  if (out & 1) { msAcc += dt; if (plcRev != 'F') pAcc += plcDM[6] * dt / 1000.0f; }   // O1 = motor CT-03, DM[106] = pulsos/s
  while (msAcc >= 1000) { H.motorS++; msAcc -= 1000; }
  if (pAcc >= 1) { H.pulsosTot += (uint32_t)pAcc; pAcc -= (uint32_t)pAcc; }
  if ((out & 64) && !(outAnt & 64)) H.ciclos++;        // O7 = aleta: cada golpe
  if (minAnt >= 0 && plcDM[2] > minAnt) ultCla = 'M';    // ultima roca clasificada
  if (ganAnt >= 0 && plcDM[3] > ganAnt) ultCla = 'G';
  minAnt = plcDM[2]; ganAnt = plcDM[3];
  // supervision de la cinta CT-03 (advertencias del ESP32; la parada la decide el operador)
  float v = plcDM[6] * MM_POR_PULSO; plcVf = (out & 1) ? (plcVf ? plcVf * 0.6f + v * 0.4f : v) : 0;
  if (out & 1) { if (!tOn) tOn = now; } else tOn = 0;
  uint8_t w = 0;
  if ((out & 1) && plcDM[6] == 0) { if (!tSinP) tSinP = now; else if (now - tSinP > T_ATASCO_MS) w |= 1; } else tSinP = 0;
  if ((out & 1) && plcVnom > 0 && tOn && now - tOn > T_ARRANQUE_MS + 2000 && plcDM[6] > 0 && plcVf < plcVnom * VEL_BAJA_PCT / 100) w |= 2;
  if ((w & 1) && !(awAnt & 1)) { logCSV("ALARMA", "CT-03 SIN PULSOS (atasco o encoder)"); H.alarmas++; }
  if (!(w & 1) && (awAnt & 1)) logCSV("ALARMA_FIN", "CT-03 SIN PULSOS");
  if ((w & 2) && !(awAnt & 2)) { logCSV("ALARMA", "CT-03 VELOCIDAD BAJA"); H.alarmas++; }
  if (!(w & 2) && (awAnt & 2)) logCSV("ALARMA_FIN", "CT-03 VELOCIDAD BAJA");
  awAnt = w; plcAw = w;
  outAnt = out;
  if (st != stAnt && st >= 0 && st <= 5) { if (stAnt >= 0) logCSV("PLC_ESTADO", PLC_EST[st]); stAnt = st; }
  for (int b = 0; b < 4; b++) {
    bool a = alm & (1 << b), aa = almAnt & (1 << b);
    if (a && !aa) { logCSV("ALARMA", PLC_ALM[b]); H.alarmas++; }
    if (!a && aa) logCSV("ALARMA_FIN", PLC_ALM[b]);
  }
  almAnt = alm;
  if (now - tSave > 600000UL) { tSave = now; guardarDB(); }   // cada 10 min
}
void hPlcMant() {                                      // datos de la pestana Mantenimiento
  int k = snprintf(J, sizeof(J), "{\"h\":%.3f,\"m\":%.1f,\"c\":%lu,\"hora\":%d,\"mt\":[", motorH(), metros(), (unsigned long)H.ciclos, (int)horaOK());
  for (int i = 0; i < NT; i++)
    k += snprintf(J + k, sizeof(J) - k, "%s[%.1f,%.2f,%.0f]", i ? "," : "", pctTarea(i), valorTarea(i), PLAN[i].intervalo);
  snprintf(J + k, sizeof(J) - k, "]}");
  enviarJ();
}
void hPlcMan() {                                       // ordenes manuales desde la HMI (con clave de operador)
  if (server.arg("k") != CLAVE_OPER) { server.send(403, "text/plain", "clave incorrecta"); return; }
  if (!plcOk || plcDM[0] != 5 || !(plcDM[9] & (1 << 9))) { server.send(409, "text/plain", "pon el selector en MAN y pulsa REARME"); return; }
  if (server.hasArg("b")) manCmd = server.arg("b").toInt() & 15;
  if (server.arg("a") == "1") { aletaPend = true; logCSV("MAN_ALETA", "HMI"); }
  char t[8]; snprintf(t, sizeof(t), "%d", manCmd); logCSV("MAN_ORDEN", t);
  server.send(200, "text/plain", "ok");
}
void hPlcDm1() {                                        // calibracion de la aleta desde la HMI (con clave de operador)
  if (server.arg("k") != CLAVE_OPER) { server.send(403, "text/plain", "clave incorrecta"); return; }
  int v = server.arg("v").toInt();
  if (v < 1 || v > 200 || plcBase < 0) { server.send(400, "text/plain", "valor fuera de rango o PLC sin conexion"); return; }
  bool ok = mbEscribir(dmDir(1), v);
  if (ok) { char t[24]; snprintf(t, sizeof(t), "DM1=%d", v); logCSV("PLC_CALIBRACION", t); }
  server.send(ok ? 200 : 502, "text/plain", ok ? "ok" : "el PLC no confirmo");
}
// ---------- Calibracion en MODO_PLC (Rev. F) ----------
bool plcClave() { if (server.arg("k") == CLAVE_OPER) return true; server.send(403, "text/plain", "clave incorrecta"); return false; }
bool plcRevF() {
  if (plcOk && plcRev == 'F') return true;
  server.send(409, "text/plain", plcOk ? "Esta funcion necesita el programa del PLC Rev F" : "PLC sin conexion"); return false;
}
void hPlcCal() {                                       // POST k + mm / ta / vb / nom=1 (tomar velocidad actual como nominal)
  if (!plcClave()) return;
  char d[120]; int k = 0; d[0] = 0; bool mal = false;
  auto num = [&](const char* n, float lo, float hi, float& x) -> bool {
    if (!server.hasArg(n) || server.arg(n).length() == 0) return false;
    x = atof(server.arg(n).c_str()); if (x < lo || x > hi) { mal = true; return false; } return true;
  };
  float x;
  if (num("mm", 5, 100, x) && fabsf(x - MM_POR_PULSO) > 0.004f) { MM_POR_PULSO = x; k += snprintf(d + k, sizeof(d) - k, "mm/p=%.2f ", x); }
  if (num("ta", 1, 20, x) && (unsigned long)(x * 1000) != T_ATASCO_MS) { T_ATASCO_MS = (unsigned long)(x * 1000); k += snprintf(d + k, sizeof(d) - k, "atasco=%.0fs ", x); }
  if (num("vb", 10, 95, x) && x != VEL_BAJA_PCT) { VEL_BAJA_PCT = x; k += snprintf(d + k, sizeof(d) - k, "velbaja=%.0f%% ", x); }
  if (server.arg("nom") == "1") {
    if (!plcOk || !(plcDM[8] & 1) || plcVf < 1) { server.send(409, "text/plain", "Pon CT-03 en marcha y espera unos segundos"); return; }
    plcVnom = plcVf; k += snprintf(d + k, sizeof(d) - k, "nominal=%.0fmm/s ", plcVnom);
  }
  if (server.arg("nom") == "0") { plcVnom = 0; k += snprintf(d + k, sizeof(d) - k, "nominal borrada "); }
  if (k) { plcCalGuardar(); logCSV("CALIBRACION", d); }
  if (mal) { server.send(400, "text/plain", "valor fuera de rango"); return; }
  server.send(200, "text/plain", k ? d : "sin cambios");
}
void hPlcEnc() {                                       // asistente del encoder: a=ini / a=can / a=fin&mm=distancia medida
  if (!plcClave() || !plcRevF()) return;
  String a = server.arg("a");
  if (a == "ini") { encIniP = posAcc; encOnP = true; ok(); return; }
  if (a == "can") { encOnP = false; ok(); return; }
  long n = posAcc - encIniP; float mm = atof(server.arg("mm").c_str());
  if (!encOnP || n < 5 || mm < 50) { server.send(409, "text/plain", "Se necesitan al menos 5 pulsos y la distancia medida (mm)"); return; }
  float v = mm / n;
  if (v < 5 || v > 100) { server.send(409, "text/plain", "Resultado fuera de rango: revisa la medida"); return; }
  MM_POR_PULSO = v; encOnP = false; plcCalGuardar();
  char d[60]; snprintf(d, sizeof(d), "mm/p=%.2f (%ld pulsos en %.0f mm)", v, n, mm); logCSV("CALIBRACION", d);
  server.send(200, "text/plain", d);
}
void hPlcDist() {                                      // aprende DM[1]: la ultima roca oscura acaba de llegar a la aleta
  if (!plcClave() || !plcRevF()) return;
  int32_t n = haySal ? ((plcDM[12] - plcDM[13]) & 0x7FFF) : -1;
  if (n < 3 || n > 200) { server.send(409, "text/plain", "Primero haz pasar una roca por la caja XRT con CT-03 en marcha"); return; }
  if (!mbEscribir(dmDir(1), (int16_t)n)) { server.send(502, "text/plain", "el PLC no confirmo"); return; }
  plcDM1 = n; char d[32]; snprintf(d, sizeof(d), "DM1=%ld (aprendido)", (long)n); logCSV("PLC_CALIBRACION", d);
  server.send(200, "text/plain", d);
}

void setup() {
  Serial.begin(115200);
  pinMode(P_ENC, INPUT); pinMode(P_PRES, INPUT); pinMode(P_CLAR, INPUT);
  pinMode(P_MARCHA, INPUT_PULLUP); pinMode(P_PARO, INPUT_PULLUP);
  pinMode(P_MOTOR, RELE_OPEN_DRAIN ? OUTPUT_OPEN_DRAIN : OUTPUT);
  pinMode(P_SOL, OUTPUT); pinMode(P_LED, OUTPUT);
  memset(aletaT, 0, sizeof(aletaT));
  motor(false); digitalWrite(P_SOL, LOW);
  for (int i = 0; i < NA; i++) AL[i] = Alarma{false, true, 0};
  if (!MODO_PLC) attachInterrupt(digitalPinToInterrupt(P_ENC), isrEnc, FALLING);
  pinMode(P_485_DE, OUTPUT); digitalWrite(P_485_DE, LOW);
  Serial2.begin(BAUDS[0], SERIAL_8N1, P_485_RX, P_485_TX);

  setenv("TZ", "<-04>4", 1); tzset();        // Bolivia UTC-4
  cargarDB(); cargarRanking(); calCargar();
  if (MODO_PLC) plcCalCargar();                      // mm/pulso (27 de fabrica), velocidad nominal y limites del modo PLC
  if (!LittleFS.begin(true)) Serial.println("LittleFS: no se pudo montar (el historial CSV no se guardara)");
  logCSV("ENCENDIDO", "ESP32");

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS, 6, 0, 8);    // canal 6, visible, hasta 8 celulares
  server.on("/", hPagina);
  server.on("/estado", hEstado);
  server.on("/plc", hPlc);
  server.on("/plc/dm1", HTTP_POST, hPlcDm1);
  server.on("/plc/man", HTTP_POST, hPlcMan);
  server.on("/plc/mant", hPlcMant);
  server.on("/plc/cal", HTTP_POST, hPlcCal);
  server.on("/plc/enc", HTTP_POST, hPlcEnc);
  server.on("/plc/dist", HTTP_POST, hPlcDist);
  server.on("/tend", hTend);
  server.on("/diag", hDiag);
  server.on("/ultimos", hUltimos);
  server.on("/historial.csv", hCSV);
  server.on("/historial_anterior.csv", hCSVold);
  server.on("/db/info", hDbInfo);
  server.on("/db/respaldo", HTTP_POST, hRespaldo);
  server.on("/db/restaurar", HTTP_POST, hRestaurar);
  server.on("/db/borrarhist", HTTP_POST, hBorrarHist);
  server.on("/db/reiniciar", HTTP_POST, hReiniciarDB);
  server.on("/paro", HTTP_POST, hParo);
  server.on("/marcha", HTTP_POST, hMarcha);
  server.on("/cal", HTTP_GET, hCal);
  server.on("/cal", HTTP_POST, hCalSet);
  server.on("/cal/fab", HTTP_POST, hCalFab);
  server.on("/cal/enc", HTTP_POST, hCalEnc);
  server.on("/cal/dist", HTTP_POST, hCalDist);
  server.on("/reset", HTTP_POST, hReset);
  server.on("/hora", HTTP_POST, hHora);
  server.on("/ack", HTTP_POST, hAck);
  server.on("/mant", HTTP_POST, hMant);
  server.on("/nominal", HTTP_POST, hNominal);
  server.on("/test", HTTP_POST, hTest);
  server.on("/diagreset", HTTP_POST, hDiagReset);
  server.on("/manifest.json", hManifest);
  server.on("/icon-192.png", [] { png(ICON192, ICON192_LEN); });
  server.on("/icon-512.png", [] { png(ICON512, ICON512_LEN); });
  server.on("/apple-touch-icon.png", [] { png(ICON180, ICON180_LEN); });
  server.on("/favicon.png", [] { png(ICON64, ICON64_LEN); });
  server.on("/qr-wa.png", [] { png(QRWA, QRWA_LEN); });
  server.on("/contacto.vcf", hVcard);
  server.on("/lead", HTTP_POST, hLead);
  server.on("/leads.csv", hLeads);
  server.on("/juego", hJuego);
  server.on("/juego/inicio", HTTP_POST, hJuegoInicio);
  server.on("/juego/apuesta", HTTP_POST, hJuegoApuesta);
  server.on("/juego/anular", HTTP_POST, hJuegoAnular);
  server.on("/juego/fin", HTTP_POST, hJuegoFin);
  server.on("/juego/reset", HTTP_POST, hRankReset);
  server.begin();

  Serial.println(MODO_PLC ? "\nMODO PLC: supervisor por RS-485 (el PLC manda la planta)." : "\nClasificador CT-03 listo. MARCHA para arrancar.");
  Serial.printf("HMI: red %s / clave %s -> http://%s\n", AP_SSID, AP_PASS, WiFi.softAPIP().toString().c_str());
  Serial.printf("Historico: %.2f h de motor, %lu ciclos de aleta, %.1f m de banda\n", motorH(), (unsigned long)H.ciclos, metros());
  Serial.println("Comandos: m = motor on/off · a = probar aleta · s = estado · i = ver sensores");
}

void loop() {
  server.handleClient();
  if (MODO_PLC) { plcPoll(); return; }   // supervisor: el control de la planta es del PLC
  static unsigned long tLoop = millis();
  unsigned long dtLoop = millis() - tLoop; tLoop = millis();
  if (dtLoop > loopMax) loopMax = dtLoop;
  if (millis() - tLoopMax > 2000) { loopMaxPub = loopMax; loopMax = 0; tLoopMax = millis(); }

  // --- diagnostico ---
  uint8_t b = leerBits();
  for (int i = 0; i < 5; i++) if (((b ^ estAnt) >> i) & 1) { cambios[i]++; tCambio[i] = millis(); }
  estAnt = b;
  if (millis() - tMu >= 20) { tMu = millis(); muestra[iMu] = b; iMu = (iMu + 1) % 200; }

  // --- marcha / paro (MARCHA por flanco: sin rearranque automatico) ---
  bool marchaPuls = (digitalRead(P_MARCHA) == LOW);
  paroActivo = (digitalRead(P_PARO) == HIGH);
  if (paroActivo) parar("PARO/SETA", 1);
  else if (marchaPuls && !marchaAnt && millis() - tMarcha > 50) arrancar("pulsador MARCHA");
  if (paroActivo != paroAnt) logCSV(paroActivo ? "CADENA_PARO_ABIERTA" : "CADENA_PARO_CERRADA", "PARO/SETA");
  paroAnt = paroActivo;
  if (marchaPuls != marchaAnt) tMarcha = millis();
  marchaAnt = marchaPuls;

  // --- Monitor Serie ---
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'm') { if (marcha) parar("serie", 0); else if (!paroActivo) arrancar("serie"); }
    if (c == 'a') { aleta(true); Serial.println("Prueba aleta"); }
    if (c == 'i') Serial.printf("PRES=%s  CLAR=%s  (pines: %d / %d)\n", leer(P_PRES, PRES_LOW) ? "HAY PIEDRA" : "libre",
                                leer(P_CLAR, CLAR_LOW) ? "CLARA" : "oscura/nada", digitalRead(P_PRES), digitalRead(P_CLAR));
    if (c == 's') Serial.printf("pulsos=%ld cola=%d total=%d mineral=%d ganga=%d vel=%.1f cm/s\n",
                                (long)pulsos, nCola, totales, mineral, ganga, velMms / 10.0);
  }
  motor(marcha);

  noInterrupts(); long p = pulsos; interrupts();

  // --- horas de motor y guardado periodico ---
  if (marcha) tMotorAcc += dtLoop;
  if (millis() - tGuardar > 60000) { tGuardar = millis(); if (marcha) guardarDB(); }

  // --- velocidad (cada 500 ms) ---
  if (millis() - tVel >= 500) {
    float dt = (millis() - tVel) / 1000.0;
    velMms = (p - pVel) * MM_POR_PULSO / dt;
    pVel = p; tVel = millis();
  }
  // --- tendencias (cada 5 s) ---
  if (millis() - tTend >= 5000) {
    tTend = millis(); tendVel[iT] = (uint16_t)velMms; tendPie[iT] = (uint8_t)(piedrasT > 255 ? 255 : piedrasT); piedrasT = 0; iT = (iT + 1) % 120;
  }

  // --- proteccion: atasco (en marcha sin pulsos) ---
  if (marcha) {
    if (AL[A_ATASCO].activa) setAlarma(A_ATASCO, false);   // se normaliza al rearrancar
    if (p != pAtasco) { pAtasco = p; tAtasco = millis(); }
    else if (millis() - tAtasco > T_ATASCO_MS) {
      setAlarma(A_ATASCO, true);
      Serial.println("ALARMA: banda sin movimiento");
      parar("alarma atasco", 3);
    }
  }

  // --- presencia (filtro 10 ms) ---
  bool presRaw = leer(P_PRES, PRES_LOW);
  if (presRaw != presFilt && millis() - tCambioPres > F_PRES_MS) { presFilt = presRaw; tCambioPres = millis(); }
  else if (presRaw == presFilt) tCambioPres = millis();

  // --- RX: guarda cada activacion con su posicion de banda ---
  float pos = posEnc();
  bool rx = leer(P_CLAR, CLAR_LOW);
  if (rx && !rxOn) { rxOn = true; rxIni = pos; tRxIni = millis(); }
  if (!rx && rxOn) {
    rxOn = false; unsigned long dRx = millis() - tRxIni;
    if (dRx >= RX_MIN_MS) { rxI[iRx] = RxInt{rxIni, pos, dRx}; iRx = (iRx + 1) % 16; }
  }

  // --- presencia: marca entrada y salida de la piedra (en pulsos) ---
  if (marcha && presFilt && !enHaz) { enHaz = true; tPresOn = millis(); pPresOn = p; pEntrada = pos; }
  if (enHaz && !presFilt) {
    enHaz = false; presDurMs = millis() - tPresOn; presDurP = p - pPresOn; pSalida = pos;
    if (nPend < 10) pend[nPend++] = Pend{pEntrada, pos};
  }

  // --- clasificacion: cuando la banda ya paso la ventana del RX ---
  while (nPend > 0 && pos >= pend[0].s + VENT_RX) {
    float a0 = pend[0].e - VENT_RX, b0 = pend[0].s + VENT_RX;
    unsigned long ms = 0;
    for (int i = 0; i < 16; i++) if (rxI[i].ms && rxI[i].b >= a0 && rxI[i].a <= b0) ms += rxI[i].ms;
    if (rxOn && rxIni <= b0 && millis() - tRxIni >= RX_MIN_MS) ms += millis() - tRxIni;
    vioClara = ms > 0; rxUltMs = ms; rxUltRes = vioClara ? 'G' : 'M';
    totales++; H.piedras++; piedrasT++;
    bool actua = (vioClara == DISPARA_CLARA);
    if (vioClara) { ganga++; H.ganga++; } else { mineral++; H.mineral++; }
    logEv(totales, vioClara ? 'G' : 'M');
    juegoPiedra(vioClara);
    char dl[40]; snprintf(dl, sizeof(dl), "%s (RX %lu ms)", vioClara ? "ganga" : "mineral", ms);
    logCSV("PIEDRA", dl);
    Serial.printf("Piedra %d -> %s (RX %lu ms en la ventana)\n", totales, vioClara ? "CLARA (ganga)" : "OSCURA (mineral)", ms);
    if (actua && nCola < 10) cola[nCola++] = pend[0].s + DIST_PULSOS;
    for (int i = 1; i < nPend; i++) pend[i - 1] = pend[i];
    nPend--;
  }

  // --- aleta ---
  if (nCola > 0 && posEnc() >= cola[0]) {
    aleta(true); aletazos++; H.ciclos++; Serial.println("   ALETA");
    for (int i = 1; i < nCola; i++) cola[i - 1] = cola[i];
    nCola--;
  }
  if (solOn && millis() - tSol >= T_ALETA_MS) aleta(false);

  // --- alarmas (cada 200 ms) ---
  static unsigned long tAl = 0;
  if (millis() - tAl >= 200) { tAl = millis(); evaluarAlarmas(); }
}
