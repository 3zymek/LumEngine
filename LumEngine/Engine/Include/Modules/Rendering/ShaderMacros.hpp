/*******************************************************/
/* /                                                 \ */
/*|-------------------|LumEngine|---------------------|*/
/*|            Cross-Platform Game Engine             |*/
/*|===================================================|*/
/*|                    GitHub:                        |*/
/*|       https://github.com/3zymek/LumEngine         |*/
/*|                                                   |*/
/*|        Copyright (c) 2025-present 3zymek          |*/
/*|          Licensed under the MIT License           |*/
/* \                                                 / */
/*******************************************************/

// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
// THIS FILE CONTAINS VULNERABLE DATA; 
// CHANGING NAME DEFINITION OF ANYTHING MIGHT BREAK SOMETHING
// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

#pragma once

// Math

#define LUMS_PI 3.14159265359



// Shader locations

#define LUMSL_POSITION 0
#define LUMSL_NORMAL 1
#define LUMSL_TEXCOORD 2
#define LUMSL_TANGENT 3
#define LUMSL_BITANGENT 4

// Overall shaders bindings

#define LUMSB_CAMERA_DATA 0
#define LUMSB_MATERIAL_DATA 1


// Screen pass shader specific

#define LUMSB_SCREEN_IMAGE 2
#define LUMSB_SCREEN_SAMPLER 3


// Light pass shader specific

#define LUMSB_LIGHT_ALBEDO 2
#define LUMSB_LIGHT_DEPTH 3
#define LUMSB_LIGHT_NORMAL 4
#define LUMSB_LIGHT_SAMPLER 5
#define LUMSB_LIGHT_DIRECTIONAL 6


#define LUMSB_SKYBOX_ARRAY 3
#define LUMSB_SKYBOX_SAMPLER 4
