/*
** gl_samplers.cpp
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

#include "gl_system.h"
#include "c_cvars.h"

#include "gl_interface.h"
#include "hw_cvars.h"
#include "gl_debug.h"
#include "gl_renderer.h"
#include "gl_samplers.h"
#include "hw_material.h"
#include "i_interface.h"

namespace OpenGLRenderer
{

extern TexFilter_s TexFilter[];


FSamplerManager::FSamplerManager()
{
	if (gl.samplerObjects)
		glGenSamplers(NUMSAMPLERS, mSamplers);
	else
		memset(mSamplers, 0, sizeof(mSamplers));

	SetParameteri(CLAMP_X, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	SetParameteri(CLAMP_Y, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	SetParameteri(CLAMP_XY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	SetParameteri(CLAMP_XY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	SetParameteri(CLAMP_NOFILTER_X, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	SetParameteri(CLAMP_NOFILTER_Y, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	SetParameteri(CLAMP_NOFILTER_XY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	SetParameteri(CLAMP_NOFILTER_XY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	for (int i = CLAMP_NOFILTER; i <= CLAMP_NOFILTER_XY; i++)
	{
		SetParameteri(i, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		SetParameteri(i, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		SetParameterf(i, GL_TEXTURE_MAX_ANISOTROPY_EXT, 1.f);

	}

	SetParameteri(CLAMP_XY_NOMIP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	SetParameteri(CLAMP_XY_NOMIP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	SetParameterf(CLAMP_XY_NOMIP, GL_TEXTURE_MAX_ANISOTROPY_EXT, 1.f);
	SetParameterf(CLAMP_CAMTEX, GL_TEXTURE_MAX_ANISOTROPY_EXT, 1.f);

	SetTextureFilterMode();


	if (gl.samplerObjects)
	{
		for (int i = 0; i < NUMSAMPLERS; i++)
		{
			FString name;
			name.Format("mSamplers[%d]", i);
			FGLDebug::LabelObject(GL_SAMPLER, mSamplers[i], name.GetChars());
		}
	}
}

FSamplerManager::~FSamplerManager()
{
	if (gl.samplerObjects)
	{
		UnbindAll();
		glDeleteSamplers(NUMSAMPLERS, mSamplers);
	}
}

void FSamplerManager::SetParameteri(int num, GLenum pname, int value)
{
	if (gl.samplerObjects)
	{
		glSamplerParameteri(mSamplers[num], pname, value);
		return;
	}

	auto &parms = mParms[num];
	switch (pname)
	{
	case GL_TEXTURE_WRAP_S: parms.wrapS = value; break;
	case GL_TEXTURE_WRAP_T: parms.wrapT = value; break;
	case GL_TEXTURE_MIN_FILTER: parms.minFilter = value; break;
	case GL_TEXTURE_MAG_FILTER: parms.magFilter = value; break;
	default: assert(false); break;
	}
}

void FSamplerManager::SetParameterf(int num, GLenum pname, float value)
{
	if (gl.samplerObjects)
	{
		glSamplerParameterf(mSamplers[num], pname, value);
		return;
	}

	assert(pname == GL_TEXTURE_MAX_ANISOTROPY_EXT);
	mParms[num].aniso = value;
}

void FSamplerManager::UnbindAll()
{
	for (int i = 0; i < IHardwareTexture::MAX_TEXTURES; i++)
	{
		glBindSampler(i, 0);
	}
}

uint8_t FSamplerManager::Bind(int texunit, int num, int lastval)
{
	unsigned int samp = mSamplers[num];
	glBindSampler(texunit, samp);
	return 255;
}

//===========================================================================
//
// GL 3.1 without sampler objects: writes sampler state 'num' into the texture
// object itself. appliedNum/appliedGeneration are the texture's cache of what
// it got last time, so unchanged textures cost nothing.
//
//===========================================================================

void FSamplerManager::ApplyToTexture(int texunit, unsigned int texid, int num, int &appliedNum, int &appliedGeneration)
{
	if (appliedNum == num && appliedGeneration == mGeneration)
		return;

	appliedNum = num;
	appliedGeneration = mGeneration;

	const auto &parms = mParms[num];
	if (texunit != 0) glActiveTexture(GL_TEXTURE0 + texunit);
	glBindTexture(GL_TEXTURE_2D, texid);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, parms.wrapS);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, parms.wrapT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, parms.minFilter);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, parms.magFilter);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, parms.aniso);
	if (texunit != 0) glActiveTexture(GL_TEXTURE0);
}


void FSamplerManager::SetTextureFilterMode()
{
	GLint bounds[IHardwareTexture::MAX_TEXTURES];

	// Unbind all
	if (gl.samplerObjects)
	{
		for(int i = IHardwareTexture::MAX_TEXTURES-1; i >= 0; i--)
		{
			glActiveTexture(GL_TEXTURE0 + i);
			glGetIntegerv(GL_SAMPLER_BINDING, &bounds[i]);
			glBindSampler(i, 0);
		}
	}

	int filter = sysCallbacks.DisableTextureFilter && sysCallbacks.DisableTextureFilter() ? 0 : gl_texture_filter;
	float aniso  = filter <= 0 || (sysCallbacks.DisableAnisotropicFiltering && sysCallbacks.DisableAnisotropicFiltering()) ? 1.0f : gl_texture_filter_anisotropic;

	for (int i = 0; i < 4; i++)
	{
		SetParameteri(i, GL_TEXTURE_MIN_FILTER, TexFilter[filter].minfilter);
		SetParameteri(i, GL_TEXTURE_MAG_FILTER, TexFilter[filter].magfilter);
		SetParameterf(i, GL_TEXTURE_MAX_ANISOTROPY_EXT, aniso);
	}
	SetParameteri(CLAMP_XY_NOMIP, GL_TEXTURE_MIN_FILTER, TexFilter[filter].magfilter);
	SetParameteri(CLAMP_XY_NOMIP, GL_TEXTURE_MAG_FILTER, TexFilter[filter].magfilter);
	SetParameteri(CLAMP_CAMTEX, GL_TEXTURE_MIN_FILTER, TexFilter[filter].magfilter);
	SetParameteri(CLAMP_CAMTEX, GL_TEXTURE_MAG_FILTER, TexFilter[filter].magfilter);

	if (gl.samplerObjects)
	{
		for(int i = 0; i < IHardwareTexture::MAX_TEXTURES; i++)
		{
			glBindSampler(i, bounds[i]);
		}
	}
	else
	{
		mGeneration++;	// every texture picks up the new filter on its next bind
	}
}


}
