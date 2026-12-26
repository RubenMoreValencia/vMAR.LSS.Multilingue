# vMAR.LSS.Multilingue

[Español](README.md) · [English](README.en.md)

## Purpose

Processes text through explicit language profiles.

## Flow

```mermaid
flowchart TD
  n0["Profile"]
  n1["analysis"]
  n2["relations and metrics"]
  n0 --> n1 --> n2
```

## Dependencies

- [vMAR.LSS](https://github.com/RubenMoreValencia/vMAR.LSS)

Place LSS repositories in sibling directories with the names shown. Transitive dependencies are required. External revisions are pinned in the existing contracts and lock files. Record LSS commits after publication.

## Python

Requires Python 3.10+, CMake 3.21+ and a C23 compiler. The interface runs the C engine without additional Python packages. Run from the project root.

```bash
python3 python/vmar_lss_multilingue.py build
python3 python/vmar_lss_multilingue.py run -- 'La evidencia confirma la mejora.' '¿Qué evidencia hay?'
```

```python
from vmar_lss_multilingue import analyze
result = analyze('La evidencia confirma la mejora.', '¿Qué evidencia hay?')
```

From the project root, run examples with PYTHONPATH=python to enable imports.

## Validation and publication

See RELEASE_ID.json for historical status and docs/VALIDACION_PUBLICACION.md for current checks. Preserve contracts and R references. Publish this directory as the repository root. The owner manages commits and publication.


## H19 multilingual coordination

Curated ES and EN profiles share explicit concept and relation identifiers. The optional native target coordinates the Spanish engines and H17 relevance assessment. See `docs/ALCANCE_H19.md` for requirements and limitations.

H22 adds contextual contracts and pilot validation. See docs/VALIDACION_H22.md and docs/CONTRATO_H22.md.
