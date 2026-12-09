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

#define LUMS_PI 3.14159265359

#define LUMSB_POSITION 0
#define LUMSB_NORMAL 1
#define LUMSB_TEXCOORD 2
#define LUMSB_TANGENT 3
#define LUMSB_BITANGENT 4

#define LUMSB_CAMERA_DATA 0
#define LUMSB_MATERIAL_DATA 1

#define LUMSB_SCREEN_IMAGE 0
#define LUMSB_SCREEN_SAMPLER 1

#define LUMSB_GEOMETRY_ALBEDO 0
#define LUMSB_GEOMETRY_NORMAL 1