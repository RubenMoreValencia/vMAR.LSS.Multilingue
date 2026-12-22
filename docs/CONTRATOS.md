# Contratos H10

| Elemento | Comportamiento |
|---|---|
| Perfil | Identidad y revisión H02, formas y reglas explícitas |
| Normalización | Minúsculas latinas, apóstrofo tipográfico normalizado, plegado español opcional |
| Léxico | Coincidencia exacta, cero o varias alternativas visibles |
| Sintaxis | Búsqueda posicional dentro de cláusula y ventana |
| Semántica | Predicado tipificado, origen, destino, polaridad y modalidad |
| Evidencia | Intervalo de bytes del texto original, productor del perfil |
| Consulta | Pistas de intención con prioridad explícita |
| Diagnóstico | Reconocidos, desconocidos, ambiguos y predicados incompletos |

Los perfiles deben declarar formas y pistas ya normalizadas según su política. La ventana permitida es de 1 a 32 tokens. Se rechazan contratos inválidos y entradas UTF-8 inválidas. El documento resultante usa la versión de esquema de H02.

Los perfiles SOV y VSO tienen pruebas estructurales sintéticas. La evaluación lingüística de H10 cubre SVO en inglés y español.
