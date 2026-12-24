#ifndef FREEWRL_MATERIAL_SAMPLERS_H
#define FREEWRL_MATERIAL_SAMPLERS_H

/*
 * Maps renderer texture-unit numbers to compact shader sampler-array indices.
 * 2D and cube samplers have independent namespaces, matching the shader
 * uniforms textureUnit[] and textureUnitCube[].
 */
#define FW_MATERIAL_SAMPLER_2D_CAPACITY 16
#define FW_MATERIAL_SAMPLER_CUBE_CAPACITY 8

typedef struct fw_material_sampler_map {
    int count;
    int units[FW_MATERIAL_SAMPLER_2D_CAPACITY];
} fw_material_sampler_map;

typedef struct fw_material_sampler_maps {
    fw_material_sampler_map texture2d;
    fw_material_sampler_map cube;
} fw_material_sampler_maps;

static inline void fw_material_sampler_map_reset(fw_material_sampler_map *map)
{
    map->count = 0;
}

static inline void fw_material_sampler_maps_reset(fw_material_sampler_maps *maps)
{
    fw_material_sampler_map_reset(&maps->texture2d);
    fw_material_sampler_map_reset(&maps->cube);
}

static inline int fw_material_sampler_map_index(
    fw_material_sampler_map *map, int capacity, int texture_unit)
{
    int i;

    if (map == 0 || capacity < 1 || capacity > FW_MATERIAL_SAMPLER_2D_CAPACITY ||
        texture_unit < 0)
        return -1;

    for (i = 0; i < map->count; ++i) {
        if (map->units[i] == texture_unit)
            return i;
    }

    if (map->count >= capacity)
        return -1;

    map->units[map->count] = texture_unit;
    return map->count++;
}

static inline int fw_material_sampler_map_unit(
    const fw_material_sampler_map *map, int capacity, int sampler_index)
{
    if (map == 0 || sampler_index < 0 || sampler_index >= map->count ||
        sampler_index >= capacity)
        return -1;
    return map->units[sampler_index];
}

#endif
