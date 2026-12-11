# Vehicle previews

The previews were created for AutoConfig with the built-in OpenAI image generator. Each model was generated as a four-panel studio contact sheet and packaged as four individual JPEGs. Vehicle names identify the models used as educational examples. The project is independent of the manufacturers.

## Prompt set

Each request used the same studio brief with one subject:

- Chevrolet Corvette C8 in warm crimson with modern mid-engine proportions.
- Ford Mustang GT S650 in satin blue with a long hood and pony-car proportions.
- BMW M4 G82 Competition in metallic emerald with an angular coupe body and twin-kidney grille.

The shared brief requested photorealistic product photography in a 2-by-2 equal grid with front three-quarter, profile, rear three-quarter and driver-side interior views. It specified a neutral charcoal studio, consistent low-key lighting, clearance around the subject, and no people, captions or watermarks. These studio simulations may differ from production models in individual trim and accessory details.

`preview-regions.json` maps each view's visible surfaces in photo pixels. The app uses those regions to composite option artwork and coordinated cabin accents at runtime. Paint and options are kept by the configuration model as viewers switch cameras.

## Photo and material refinements

The built-in OpenAI image generator retouched the three contact sheets for more detail in the highlights and shadows. The retouch prompt retained the original paint, camera framing, panel boundaries and positions of wheels, seats and trim. The packaged twelve views were checked against their original landmarks before their existing compositing regions were reused. AutoConfig displays the views using cubic upscaling and restrained detail enhancement.

The `finishes` directory contains four original images generated for the relevant options. Prompts described a straight-on transparent forged alloy wheel with machined spokes and a visible brake rotor, a matte cognac automotive leather macro, a dark perforated titanium speaker mesh macro, and a dark satin carbon-fiber twill macro. These assets are composited to fit the corresponding photographed surfaces and their existing lighting.
