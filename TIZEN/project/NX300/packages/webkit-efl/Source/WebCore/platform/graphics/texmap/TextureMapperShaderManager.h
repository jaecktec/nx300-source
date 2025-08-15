/*
 Copyright (C) 2012 Nokia Corporation and/or its subsidiary(-ies)

 This library is free software; you can redistribute it and/or
 modify it under the terms of the GNU Library General Public
 License as published by the Free Software Foundation; either
 version 2 of the License, or (at your option) any later version.

 This library is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 Library General Public License for more details.

 You should have received a copy of the GNU Library General Public License
 along with this library; see the file COPYING.LIB.  If not, write to
 the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 Boston, MA 02110-1301, USA.
 */

#ifndef TextureMapperShaderManager_h
#define TextureMapperShaderManager_h

#if USE(ACCELERATED_COMPOSITING) && USE(TEXTURE_MAPPER)

#include "FloatQuad.h"
#include "IntSize.h"
#if PLATFORM(QT)
#include "OpenGLShims.h"
#endif
#include "TextureMapper.h"
#include "TransformationMatrix.h"
#include <wtf/HashMap.h>
#include <wtf/PassRefPtr.h>
#include <wtf/RefPtr.h>

#if USE(TIZEN_TEXTURE_MAPPER)
#include <Evas_GL.h>
#endif

namespace WebCore {

typedef void* ShaderType;

class BitmapTexture;
class TextureMapperShaderManager;

class TextureMapperShaderProgram : public RefCounted<TextureMapperShaderProgram> {
public:
    GLuint id() { return m_id; }
    GLuint vertexAttrib() { return m_vertexAttrib; }
    TextureMapperShaderProgram(Evas_GL_API*);
    virtual ~TextureMapperShaderProgram();

    template<class T>
    static ShaderType shaderType()
    {
        static int type = 0;
        return &type;
    }

    virtual void prepare(float opacity, const BitmapTexture*) { }
    GLint matrixVariable() const { return m_matrixVariable; }
    GLint sourceMatrixVariable() const { return m_sourceMatrixVariable; }
    GLint sourceTextureVariable() const { return m_sourceTextureVariable; }
    GLint opacityVariable() const { return m_opacityVariable; }

protected:
    void getUniformLocation(GLint& var, const char* name);
    void initializeProgram();
    virtual const char* vertexShaderSource() const = 0;
    virtual const char* fragmentShaderSource() const = 0;

    GLuint m_id;
    GLuint m_vertexAttrib;
    GLuint m_vertexShader;
    GLuint m_fragmentShader;
    GLint m_matrixVariable;
    GLint m_sourceMatrixVariable;
    GLint m_sourceTextureVariable;
    GLint m_opacityVariable;
#if USE(TIZEN_TEXTURE_MAPPER)
    Evas_GL_API* m_api;
#endif
};

class TextureMapperShaderProgramSimple : public TextureMapperShaderProgram {
public:
#if USE(TIZEN_TEXTURE_MAPPER)
    static PassRefPtr<TextureMapperShaderProgramSimple> create(Evas_GL_API*);
#else
    static PassRefPtr<TextureMapperShaderProgramSimple> create();
#endif
    virtual void prepare(float opacity, const BitmapTexture*);

private:
    virtual const char* vertexShaderSource() const;
    virtual const char* fragmentShaderSource() const;
#if USE(TIZEN_TEXTURE_MAPPER)
    TextureMapperShaderProgramSimple(Evas_GL_API*);
#else
    TextureMapperShaderProgramSimple();
#endif
};

class TextureMapperShaderProgramOpacityAndMask : public TextureMapperShaderProgram {
public:
#if USE(TIZEN_TEXTURE_MAPPER)
    static PassRefPtr<TextureMapperShaderProgramOpacityAndMask> create(Evas_GL_API*);
#else
    static PassRefPtr<TextureMapperShaderProgramOpacityAndMask> create();
#endif
    virtual void prepare(float opacity, const BitmapTexture*);
    GLint maskMatrixVariable() const { return m_maskMatrixVariable; }
    GLint maskTextureVariable() const { return m_maskTextureVariable; }

private:
    static int m_classID;
    virtual const char* vertexShaderSource() const;
    virtual const char* fragmentShaderSource() const;
#if USE(TIZEN_TEXTURE_MAPPER)
    TextureMapperShaderProgramOpacityAndMask(Evas_GL_API*);
#else
    TextureMapperShaderProgramOpacityAndMask();
#endif
    GLint m_maskMatrixVariable;
    GLint m_maskTextureVariable;
};

class TextureMapperShaderManager {
public:
    TextureMapperShaderManager();
    virtual ~TextureMapperShaderManager();

    template<class T>
    PassRefPtr<T> getShaderProgram()
    {
        ShaderType shaderType = TextureMapperShaderProgram::shaderType<T>();
        TextureMapperShaderProgramMap::iterator it = m_textureMapperShaderProgramMap.find(shaderType);
        if (it != m_textureMapperShaderProgramMap.end())
            return static_cast<T*>(it->second.get());

        RefPtr<T> t = T::create(m_api);
        m_textureMapperShaderProgramMap.add(shaderType, t);
        return t;
    }
#if USE(TIZEN_TEXTURE_MAPPER)
    void setEvasGLAPI(Evas_GL_API* api) { m_api = api; }
#endif
private:
    typedef HashMap<ShaderType, RefPtr<TextureMapperShaderProgram> > TextureMapperShaderProgramMap;
    TextureMapperShaderProgramMap m_textureMapperShaderProgramMap;
#if USE(TIZEN_TEXTURE_MAPPER)
    Evas_GL_API* m_api;
#endif
};

}

#endif

#endif // TextureMapperShaderManager_h
