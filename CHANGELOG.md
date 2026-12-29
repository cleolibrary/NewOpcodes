# CHANGELOG

## v2.6.0

- Changed `0D41 SETUP_SHAPE_VERTEX` and `0D45 ROTATE_SHAPE_VERTICES` to use the shared vertex array when pVerts = 1
- Changed `0D5B DRAW_SPOTLIGHT`, `0D65 PRINT_TEMPORARY_TEXT`, `0D66 PRINT_TEMPORARY_TEXT_EX`, `0D7E DRAW_2D_SPRITE` and `0D7F DRAW_2D_SPRITE_WITH_GRADIENT` to set the condition result to false when the queue is full
- Changed `0D40`, `0D41` and `0D45` to return false instead of crashing the game or writing past the buffer on invalid vertex count
- Fixed `0D41 SETUP_SHAPE_VERTEX` swapping red and blue color channels
- Fixed `0D5B DRAW_SPOTLIGHT` drawing a spotlight only when there was another spotlight drawn by the game
- Fixed `0D3F FIND_INTERSECTION_BETWEEN_CIRCLES` incorrectly handling circles with the same center
- Fixed `0D1D INTERPOLATE_MATRIX` and `0D1E QUAT_SLERP` not using the shortest interpolation path
- Fixed `0D51 DRAW_PERMANENT_SHADOW` incorrectly handling `time`, making permanent shadows expire after 1 ms

**BREAKING CHANGES**

- [CLEO 5 only] Changed `0D72 GET_GAME_VOLUME` and `0D73 GET_SCREEN_WIDTH_AND_HEIGHT` to return whole numbers instead of floats when the type is 0 (INT). To keep the old behavior, rename the script to .cs4.

## v2.5.1

- Fixed a regression with the drawing opcodes (0D7E `draw_sprite_with_texture`, 0D7F, 0D40 `draw_shape`, 0D64/0D5B, etc.) rendering nothing
- Fixed 0D7E `draw_sprite_with_texture` and 0D7F `draw_gradient_sprite_with_texture` not scaling their coordinates to the actual resolution

## v2.5.0

### Features

- Update to latest plugin-sdk (old version used custom build from 2013-2014)
- Add automatic release publishing
- Update to Visual Studio 2022 and remove hardcoded file paths

### Fixes

- Fixed a potential string handling issue that could occur with long texture names.
- Fixed TXD lookup using the texture name instead of the TXD name.
- Fixed sprite draw commands using the wrong color
- Fixed alpha being applied to objects that aren't RenderWare atomics.
- Fixed a cleanup issue in TxdManager::CleanAll caused by validating the wrong TXD slot.
- Fixed 0D4F (SET_STRUCT_FIELD) writing garbage instead of the intended number value

## v2.0-2.1 - August 27, 2014

- disabled opcodes

```text
0D62: set_car 0@ remap_texture 1@
0D63: set_car 0@ color PRIMARY_COLOR RGB 255 255 255
0D67: set_audiostream 0@ position_time 30.0
0D68: 1@ = get_audiostream 0@ position_time
0D69: 1@ = set_audiostream 0@ effect AUDIOSTREAMEFFECT_ECHO priority 0
0D6A: remove_audiostream 0@ effect 1@
0D6B: set_audiostream_effect 0@ parameters_from_buf 1@
0D6C: get_audiostream_effect 0@ parameters_to_buf 1@
0D6D: reset_audiostream_effect 0@
0D6E: set_audiostream 0@ attribute AUDIOSTREAMATTR_PAN to -1.0
0D6F: 1@ = get_audiostream 0@ attribute AUDIOSTREAMATTR_PAN
0D70: set_3d_audiostream 0@ _3d_attributes_mode 3DAUDIOSTREAM3DMODE_NORMAL min -1.0 max -1.0 iangle -1 oangle -1 outvol -1.0
0D71: get_3d_audiostream 0@ _3d_attributes_mode_to 1@ min_to 2@ max_to 3@ iangle_to NULL oangle_to NULL outvol_to NULL
```

- added opcodes

```text
0D74: 1@ = component 0@ parent_component
0D75: 1@ = component 0@ num_objects
0D76: 1@ = component 0@ object 0
0D77: object_atomic 0@ hide 1
0D78: 2@ = get_object 0@ atomic_flag 1@
0D79: set_object %1d% atomic_flag %2d% state %3d%
0D7A: 1@ = get_object 0@ num_materials // IF and SET
0D7B: 1@ = get_object 0@ material 0 texture // IF and SET
0D7C: 0@ = load_texture_dds_from "image.dds" // IF and SET
0D7D: clean_loaded_texture 0@
0D7E: draw_sprite_with_texture 0@ at_cornerA 100.0 100.0 cornerB 300.0 300.0 color 255 255 255 255 angle 0.0
0D7F: draw_gradient_sprite_with_texture 0@ at_cornerA 100.0 100.0 cornerB 300.0 300.0 colors 255 255 255 255  255 255 255 255  255 255 255 255  255 255 255 255 angle 0.0
```
