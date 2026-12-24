# Build notes

[Back to README](../README.md)

## Hull

The project uses a white PVC-board body. The concept visualization shows a tapered front, flat-bottom hull, electronics hatch, twin rear propellers and a decorative stripe. Actual dimensions, thickness, displacement, fastening method and waterproofing system are not documented in the supplied report. These details should be determined from the physical boat, component specifications and applicable safety requirements.

Suggested documentation to add after verifying the physical system:

- Overall length, beam, hull weight and usable payload.
- Board thickness, assembly photos and actual hatch/seal details.
- Arduino, Bluetooth module, drivers and motor model numbers.
- Battery chemistry, voltage, capacity and protection system.
- Verified circuit schematic.
- Bench-test results, measured runtime/range and physical trial footage.

## Animation files

- `assets/animation/rc-boat-loop.gif`: 640-pixel-wide continuous looping preview for the README.
- `assets/animation/rc-boat-loop.mp4`: five-second, 24 FPS higher-resolution video clip without audio.
- `assets/images/white-pvc-boat-concept.png`: concept still image.
- `assets/diagrams/system-architecture.dot`: editable Graphviz diagram source.
- `assets/diagrams/system-architecture.png`: rendered diagram.

The animation shows a proposed visual refinement with a navy stripe, not a photograph, engineering validation or an exact CAD drawing.

To re-render the editable architecture diagram (requires Graphviz):

```bash
dot -Tpng -Gdpi=150 assets/diagrams/system-architecture.dot -o assets/diagrams/system-architecture.png
```

## Source provenance

Both Arduino sketches are transcribed from [the original report](RC_Boat_Source.pdf). PDF page breaks were removed; the movement behavior, pin assignments, speed values and limitations remain unchanged. All other documents and the offline tests were created to explain and validate the command mappings.

## Repository publication

After extracting the project folder, create an empty GitHub repository, open the extracted folder in VS Code and initialize Git. Only publish files you have permission to share; review the source PDF, third-party references and project credits before pushing. No license was assigned without the project owner choosing one.
