# GrandTerrain initial direction

Working title: GrandTerrain. The name and design are provisional.

## Goal

Create a distinctive, large-scale Bedrock landscape using original code and original generation rules. The early focus is on terrain silhouette and scale, before adding biome rules, caves, rivers, or structures.

## First visual identity

- Oceans have broad deep basins and visible continental shelves.
- Continents are bent and irregular rather than circular blobs.
- Long mountain belts rise from highlands, with breaks and broad valleys between them.
- Plateaus and lower basins provide large changes in elevation across long distances.

## Prototype implementation

The standalone height function uses separate deterministic noise fields for coordinate warping, continentalness, mountain ridges, plateau masks, and small surface detail. Each field uses a different seed salt so changing one feature does not simply duplicate another.

## Not yet connected

The sampler is not called by Bedrock's chunk generator. The mod currently only loads and logs its lifecycle. Before worldgen code can affect a save, the exact client-side generation path and safe hook point must be verified for LeviLamina 26.20.x. Do not describe this as an in-game terrain mod until a new world visibly uses the generated terrain.
