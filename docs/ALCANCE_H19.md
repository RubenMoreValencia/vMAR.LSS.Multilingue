# LSS-H19 · Generalización multilingüe

## Contrato compartido

Los perfiles EN y ES contienen identificadores de conceptos y relaciones curados explícitamente. La salida conserva intervalos de bytes UTF-8, productor y atributos de polaridad y modalidad. La alineación compara multiconjuntos de firmas resueltas sobre documentos emparejados por el investigador. Las firmas sin correspondencia se registran por separado. La igualdad de identificadores constituye una hipótesis de alineación limitada al vocabulario piloto.

## Coordinación

La ruta española nativa ejecuta PLN, UDTMT, ADTR.Textual y Expansion. Proyecta candidatos de Expansion al vocabulario compartido y consulta el alcance H15 cuando identifica un predicado único. Si H08 incorpora una partícula en el sujeto, el adaptador admite un sustantivo curado único en el mismo alcance y hasta cinco tokens del predicado. Los casos dudosos quedan sin resolver.

La ruta inglesa utiliza vMAR.LSS.EN y el analizador de vMAR.LSS.Multilingue. Ambos producen relaciones y dependencias del esquema común. La interfaz coordination.h permite evaluar firmas de ambos idiomas con la regla H17 y características y controles de alcance proporcionados por el consumidor. No se ejecutan los diccionarios españoles sobre texto inglés. La adaptación completa de las heurísticas nativas españolas al inglés requiere trabajo adicional.

## Validación

El consumidor R compara las firmas con siete pares anotados sintéticos, verifica el algoritmo C de alineación con un oráculo R y registra precisión, exhaustividad y F1 por ruta. También registra pares con acuerdo y evidencia presente. Los casos con objeto ausente quedan sin relación. La ruta española nativa puede omitir relaciones modales que el perfil común reconoce. Una omisión cuenta como falso negativo en las métricas.

## Límites

El piloto cubre un vocabulario reducido y orden local. No realiza traducción libre, equivalencia semántica automática ni análisis completo de subordinación. Los perfiles no establecen equivalencia entre documentos por sí solos. La evaluación con corpus independientes y anotaciones humanas por fenómeno queda pendiente.

Para construir la coordinación opcional se requieren LSS_H19_NATIVE=ON, LSS_H17_MODELS=ON, VMAR_PREFIX y las fuentes hermanas de Expansion y sus dependencias. El paquete de validación configura el conjunto completo.
