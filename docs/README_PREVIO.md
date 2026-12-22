# vMAR.LSS.Multilingue · LSS-H10

Núcleo común C23 para perfiles lingüísticos declarativos. Utiliza los contratos de documentos, tokens, dependencias, relaciones y perfiles de vMAR.LSS H02. El paquete de idioma vMAR.LSS.EN suministra un primer perfil inglés.

## Construcción local

Coloque este directorio junto a vMAR.LSS.

~~~sh
cmake -S . -B build-h10-core -DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_COMPILER=clang
cmake --build build-h10-core --parallel
ctest --test-dir build-h10-core --output-on-failure
~~~

Si no se encuentra H02 como directorio hermano, indique `-DVMAR_LSS_SOURCE_DIR=/ruta/vMAR.LSS` o configure el paquete instalado con `CMAKE_PREFIX_PATH`.

## Contratos

El consumidor aporta un perfil válido con formas, lemas, rasgos, conceptos, operadores, pistas de intención, orden y ventana. Los identificadores conceptuales son correspondencias propuestas por el responsable del perfil. La API conserva alternativas y desconocidos. Las entradas ambiguas no se resuelven automáticamente.

Se admiten estrategias acotadas SVO, SOV y VSO. Son heurísticas de posición con límites de cláusula, sin análisis sintáctico completo. La polaridad y modalidad se estiman con marcadores previos al predicado. Los predicados conocidos sin argumentos suficientes quedan pendientes. Las relaciones se registran en el documento H02 con intervalos originales en bytes UTF-8.

El perfil se toma prestado durante la llamada. El resultado posee su documento y sus vistas. Las posiciones y alternativas de entrada se interpretan con el perfil que produjo el resultado. Libere con `lss_mlng_free`.

## Límites

El tokenizador piloto cubre letras latinas, dígitos, guion bajo, marcas combinadas y apóstrofos internos. La conversión de mayúsculas cubre ASCII y Latin-1. El plegado opcional de vocales españolas precompuestas no realiza NFC ni normalización Unicode universal. Las reglas de orden no resuelven voz pasiva, elipsis, sujetos tácitos, flexión libre ni alcance lógico complejo.

La presencia de una relación no prueba verdad o causalidad. La integración de los motores españoles históricos H04–H09 con este contrato común queda como trabajo de ampliación. H10 conserva esos repositorios sin modificaciones.

## Instalación

Instale H02 y luego este paquete en el mismo prefijo. El paquete CMake instalado se llama `vmar_lss_multilingue` y exporta `vmar_lss_multilingue::vmar_lss_multilingue`. Las dependencias añadidas con EXCLUDE_FROM_ALL se instalan por separado.
