/*
** gl_samplers.h
**
** Texture sampler handling
**
**---------------------------------------------------------------------------
**
** Copyright 2015-2019 Christoph Oelckers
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

#ifndef __GL_SAMPLERS_H
#define __GL_SAMPLERS_H

#include "gl_hwtexture.h"
#include "textures.h"

namespace OpenGLRenderer
{


class FSamplerManager
{
	unsigned int mSamplers[NUMSAMPLERS];

	// GL 3.1 without sampler objects: the sampler states are kept here and written into
	// the texture objects themselves when they get bound (see ApplyToTexture).
	struct SamplerParms
	{
		int wrapS = GL_REPEAT;
		int wrapT = GL_REPEAT;
		int minFilter = GL_NEAREST_MIPMAP_LINEAR;
		int magFilter = GL_LINEAR;
		float aniso = 1.f;
	};
	SamplerParms mParms[NUMSAMPLERS];
	int mGeneration = 0;	// bumped whenever mParms change, so textures know to reapply them

	void SetParameteri(int num, GLenum pname, int value);
	void SetParameterf(int num, GLenum pname, float value);
	void UnbindAll();

public:

	FSamplerManager();
	~FSamplerManager();

	uint8_t Bind(int texunit, int num, int lastval);
	void ApplyToTexture(int texunit, unsigned int texid, int num, int &appliedNum, int &appliedGeneration);
	void SetTextureFilterMode();


};

}
#endif
