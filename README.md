# Ingenio Minero Inteligente

Maqueta a escala de una **planta concentradora de mineral** controlada por un **PLC TRILOGIC T100MD-2424+** y supervisada por una **HMI web en un ESP32** enlazada por **RS-485 / Modbus RTU**. Proyecto final de la asignatura *Autómatas Programables II* (ETN 801), carrera de Ingeniería Electrónica, Universidad Autónoma Tomás Frías (UATF), Potosí, Bolivia, 2026.

![Vista general de la planta](fotos/planta_01.jpg)

El repositorio reúne la versión final del proyecto: programa del PLC, código del ESP32, planos de corte, guías de armado paso a paso, planos eléctricos, informe final y fotografías de la planta terminada.

## Qué hace la planta

```
Mineral ─► CT-01 ─► TK-2 ─► ZR-01 ─► AV-01 ─► CT-03 ─► Caja XRT ─► Aleta ─► Bandeja mineral (roca oscura)
           cinta    tolva   zaranda  alimen-  cinta                   │
           de carga         │        tador    clasificadora           └────► Bandeja ganga (roca clara)
                            ▼        │
                          Finos      └─ MD-01 detector de metal ─► parada ─► Bandeja de metales
```

- **Arranque en cascada** aguas abajo → aguas arriba, con preaviso sonoro de 3 s.
- **Parada con vaciado** de cintas en orden inverso.
- **Control de nivel** de la tolva TK-2 con histéresis (LSH 85 % / LSL 55 %).
- **Clasificación por sensores**: la caja "XRT" (simulada con sensores de reflectancia infrarroja E3F-DS30C4) distingue roca oscura (mineral) de clara (ganga); una **cola de seguimiento sincronizada con un encoder** dispara la aleta cuando la roca llega a ella.
- **Seguridad**: seta de emergencia, pull-cord, parada por metal extraño con rearme enclavado.
- **Modo manual** por equipo desde la HMI, con vigilancia de la comunicación (watchdog de 2 s).
- **HMI web** (estilo ISA-101) servida por el ESP32 como punto de acceso WiFi: estado de la planta, alarmas, mantenimiento y **calibración guiada** (encoder, velocidad de cinta, sensores, distancia a la aleta).

## Estructura del repositorio

| Carpeta | Contenido |
|---|---|
| [`docs`](docs) | Informe final en formato APA 7 (PDF y Word) y ficha de componentes |
| [`plc`](plc) | Programa para **i-TRiLOGI 7.11** (`Ingenio_Minero_RevF.PC7`), listado del ladder (PDF), funciones TBASIC y tabla de entradas/salidas |
| [`esp32`](esp32) | HMI web del ESP32 (maestro Modbus) para Arduino IDE |
| [`electrico`](electrico) | Plano eléctrico, cableado por etapas y guía de armado del tablero |
| [`mecanico`](mecanico) | Planos de **corte láser** (DXF/SVG: MDF 2,5 mm, MDF 4 mm, acrílico 3 mm), despiece, plano general, identificación de piezas y maqueta 3D interactiva |
| [`mecanico/guias-armado`](mecanico/guias-armado) | Guía general, guías por etapas, plantillas 1:1 y montaje de motores |
| [`fotos`](fotos) | Planta terminada |

## Cómo usarlo

### Programa del PLC
1. Instala **i-TRiLOGI 7.11** (Triangle Research International). La versión 6 no simuló correctamente este programa.
2. Abre `plc/Ingenio_Minero_RevF.PC7`. El ladder y las 9 funciones TBASIC vienen dentro del mismo archivo.
3. Compila con **F8**, simula y transfiere al PLC por el puerto RS-485.

### HMI en el ESP32
1. Abre `esp32/Planta_PLC_ESP32_HMI/Planta_PLC_ESP32_HMI.ino` en **Arduino IDE** con el núcleo **ESP32 de Espressif** instalado. Solo usa librerías incluidas en ese núcleo.
2. Revisa `#define MODO_PLC 1` y **cambia las claves** de ejemplo (`AP_PASS` para la red WiFi y `CLAVE_OPER` para las órdenes desde la HMI).
3. Conexión al PLC con un módulo **MAX485**: RO → GPIO16, DI → GPIO17, DE+RE → GPIO4; A/B al puerto RS-485 del PLC.
4. Conéctate a la red WiFi `CT03-HMI` y abre `http://192.168.4.1`.

El ESP32 detecta solo la velocidad (38 400 baudios en nuestro equipo) y la dirección Modbus de los registros DM buscando la firma que el programa deja en DM[99].

### Construcción mecánica
1. Manda a cortar las hojas de `mecanico/corte-laser` en un taller de corte láser.
2. Imprime `mecanico/identificar_piezas.pdf` para reconocer cada pieza.
3. Sigue `mecanico/guias-armado` en orden: guía general y luego las etapas.

## Mapa de memoria del PLC (resumen)

| Registro | Contenido |
|---|---|
| DM[1] | Distancia caja XRT → aleta, en pulsos del encoder |
| DM[99] | Firma del programa (802) |
| DM[100] | Estado: 0 parada, 1 arrancando, 2 en marcha, 3 vaciando, 4 falla, 5 manual |
| DM[101]–DM[104] | Contadores: total, mineral, ganga, metal |
| DM[105] | Alarmas (bits): 1 seta, 2 pull-cord, 4 metal, 8 TK-2 llena |
| DM[106] | Velocidad de CT-03 (pulsos/s) |
| DM[107]–DM[109] | Imagen de entradas, salidas y relés internos |
| DM[112]–DM[113] | Posición de la banda y de la última roca (calibración) |
| DM[120]–DM[122] | Órdenes manuales, señal de vida del ESP32 y acuse de corte |

El detalle completo está en el informe final y en `plc/Programa_PLC.pdf`.

## Componentes principales

PLC TRILOGIC T100MD-2424+ · ESP32 DevKit · módulo MAX485 · fuente 24 V 10 A · motorreductores JGA25-370 · motores RS-380 con masa excéntrica · solenoide JF-0530B con SSR-25DD · sensores E3F-DS30C4 · sensores inductivos (detector de metal y encoder) · conversores reductores LM2596 y XL4016 · estructura de MDF cortado con láser y perfiles de aluminio. La lista completa con características está en `docs/componentes.pdf`.

## Qué no se incluye

Los manuales del PLC y el software i-TRiLOGI pertenecen a Triangle Research International; descárgalos desde su sitio oficial.

## Autor

**Eber Condori Fernández**, estudiante de Ingeniería Electrónica, UATF, Potosí, Bolivia.

Si usas este proyecto como referencia, cita el repositorio y su autor.

## Licencia

Este trabajo se publica bajo la licencia [Creative Commons Atribución-NoComercial-CompartirIgual 4.0 Internacional (CC BY-NC-SA 4.0)](https://creativecommons.org/licenses/by-nc-sa/4.0/deed.es). Puedes copiarlo, adaptarlo y compartirlo **citando al autor**, **sin fines comerciales** y publicando tus obras derivadas **con la misma licencia**. Ver [`LICENSE`](LICENSE).

Usarlo como referencia para aprender está permitido y es bienvenido; presentarlo como trabajo propio en una evaluación académica no lo está.
