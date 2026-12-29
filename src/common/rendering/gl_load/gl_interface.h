/*
** gl_interface.h
**
** OpenGL system interface
**
**---------------------------------------------------------------------------
**
** Copyright 2005-2019 Christoph Oelckers
** Copyright 2017-2025 GZDoom Maintainers and Contributors
** Copyright 2025-2026 UZDoom Maintainers and Contributors
**
** SPDX-License-Identifier: GPL-3.0-or-later
**
**---------------------------------------------------------------------------
**
** Code written prior to 2026 is also licensed under:
**
** SPDX-License-Identifier: BSD-3-Clause
**
**---------------------------------------------------------------------------
**
*/

#ifndef R_RENDER
#define R_RENDER

#include "m_argv.h"
struct RenderContext
{
	unsigned int flags;
	unsigned int maxuniforms;
	unsigned int maxuniformblock;
	unsigned int uniformblockalignment;
	float glslversion;
	int max_texturesize;
	char * vendorstring;
	char * modelstring;

	// OpenGL 3.1 compatibility tier. When compat31 is set, the features below
	// must be checked before use; outside the tier they are always available.
	// Shader in/out locations are always assigned with glBind*Location in this tier.
	bool compat31;
	bool samplerObjects;		// 3.3 / GL_ARB_sampler_objects
	bool packedNormals;			// 3.3 / GL_ARB_vertex_type_2_10_10_10_rev
	bool multisampleTextures;	// 3.2 / GL_ARB_texture_multisample
	bool syncObjects;			// 3.2 / GL_ARB_sync
	bool depthClamp;			// 3.2 / GL_ARB_depth_clamp
};

extern RenderContext gl;

EXTERN_FARG(glversion);

#endif
