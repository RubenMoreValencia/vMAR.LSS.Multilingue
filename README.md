> **Continuidad H21** · Consulta [el expediente de cierre](docs/CIERRE_H21.md). H20 aprobado por el investigador. H21 pendiente de aceptación local.

# vMAR.LSS.Multilingue

[Español](README.md) · [English](README.en.md)

## Función

Procesa texto mediante perfiles lingüísticos explícitos.

## Flujo

```mermaid
flowchart TD
  n0["Perfil"]
  n1["análisis"]
  n2["relaciones y métricas"]
  n0 --> n1 --> n2
```

## Dependencias

- [vMAR.LSS](https://github.com/RubenMoreValencia/vMAR.LSS)

Ubica los repositorios LSS como carpetas hermanas con los nombres indicados. Se requieren las dependencias transitivas. Las revisiones externas se fijan en los contratos y archivos lock existentes. Registra los commits LSS después de publicar.

## Python

Requiere Python 3.10+, CMake 3.21+ y un compilador C23. La interfaz ejecuta el motor C sin paquetes Python adicionales. Ejecuta desde la raíz del proyecto.

```bash
python3 python/vmar_lss_multilingue.py build
python3 python/vmar_lss_multilingue.py run -- 'La evidencia confirma la mejora.' '¿Qué evidencia hay?'
```

```python
from vmar_lss_multilingue import analyze
result = analyze('La evidencia confirma la mejora.', '¿Qué evidencia hay?')
```

Desde la raíz, ejecuta los ejemplos con PYTHONPATH=python para habilitar las importaciones.

## Validación y publicación

Consulta RELEASE_ID.json para el estado histórico y docs/VALIDACION_PUBLICACION.md para las comprobaciones actuales. Conserva los contratos y referencias R. Publica el contenido de esta carpeta como raíz del repositorio. Los commits y la publicación corresponden al propietario.


## H19 · Coordinación multilingüe

Los perfiles curados ES y EN comparten identificadores explícitos de conceptos y relaciones. `lss_mlng_align` contrasta firmas y conserva los casos sin resolver. La ruta opcional `LSS_H19_NATIVE` coordina los motores españoles y la evaluación H17 para firmas de ambos idiomas. Requiere los proveedores H17 y `VMAR_PREFIX`. Consulta `docs/ALCANCE_H19.md`.

## LSS-H22 · Candidato de validación

La revisión H22 añade contratos contextuales compatibles con las interfaces existentes. Consulte [la validación](docs/VALIDACION_H22.md) para el alcance y las limitaciones.
