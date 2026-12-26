# Contrato multilingüe H22

lss_mlng_context_candidates valida el perfil y devuelve todas las formas coincidentes. El consumidor proporciona arreglos de candidatos e identificadores de 32 bytes por elemento. Los identificadores entry:N se interpretan junto a la identidad y revisión del perfil. Los textos de lema y concepto son vistas del perfil.

La categoría usa las etiquetas noun, pronoun, verb, aux, particle u other. Los rasgos explícitos number, gender, person, tense y mood se leen de la cadena de características cuando su valor pertenece al vocabulario admitido. Los valores desconocidos quedan sin informar. La selección se realiza mediante lss_ctx_resolve.

Los perfiles actuales son pilotos. Los rasgos faltantes y las formas no cubiertas requieren recursos anotados adicionales.
