# IHTA Directivity

This library aims to implement a unified interface to multiple directivity formats.
Currently [`SOFA`](https://www.sofaconventions.org/mediawiki/index.php/SOFA_conventions) is supported with the aim to support [`DAFF`](https://www.opendaff.org/) next.
The supported conventions within the formats are described below.

## `SOFA`

The currently supported conventions are:

### Impulse Responses

- SimpleFreeFieldHRIR (v0.4 -> v1.0)

### Transfer Functions

- SimpleFreeFieldHRTF (v1.0)
- FreeFieldDirectivityTF (v1.0 -> v1.1)
