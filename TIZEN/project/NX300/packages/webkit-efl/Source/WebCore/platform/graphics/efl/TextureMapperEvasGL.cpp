/*
 Copyright (C) 2010 Nokia Corporation and/or its subsidiary(-ies)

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

#include "config.h"

#if USE(TIZEN_TEXTURE_MAPPER)

#include "TextureMapperEvasGL.h"

#include "GraphicsContext.h"
#include "GraphicsContext3D.h"
#include "Image.h"
#include "Timer.h"
#include <wtf/HashMap.h>
#include <wtf/PassRefPtr.h>
#include <wtf/RefCounted.h>

#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>

#include "PlatformContextCairo.h"
#include <stdio.h>
#include <wtf/text/CString.h>

namespace WebCore {

inline static void debugGLCommand(const char* command, int line)
{
    const GLenum err = glGetError();
    if (!err)
        return;
    printf("[TextureMapper] Command failed: %s (%x)\n", command, err);
    ASSERT_NOT_REACHED();
}

#define DEBUG_GL_COMMANDS

#ifdef DEBUG_GL_COMMANDS
#define GL_CMD(x) \
        m_context3D->x; debugGLCommand(#x, __LINE__);
#else
#define GL_CMD(x) m_context3D->x
#endif

struct TextureMapperGLData {
    static struct GlobalGLData {
        enum ShaderProgramIndex {
            NoProgram = -1,
            SimpleProgram,
            OpacityAndMaskProgram,
            ClipProgram,

            ProgramCount
        };

        enum ShaderVariableIndex {
            InMatrixVariable,
            InSourceMatrixVariable,
            InMaskMatrixVariable,
            OpacityVariable,
            SourceTextureVariable,
            MaskTextureVariable,

            VariableCount
        };

        struct ProgramInfo {
            GLuint id;
            GLuint vertexAttrib;
            GLint vars[VariableCount];
        };

        GLint getUniformLocation(GraphicsContext3D* context3D, ShaderProgramIndex prog, ShaderVariableIndex var, const char* name)
        {
            GraphicsContext3D* m_context3D = context3D;
            return programs[prog].vars[var] = GL_CMD(getUniformLocation(programs[prog].id, name))
        }

        void createShaderProgram(GraphicsContext3D* context3D, const char* vertexShaderSource, const char* fragmentShaderSource, ShaderProgramIndex index)
        {
            GraphicsContext3D* m_context3D = context3D;
            GLuint vertexShader = GL_CMD(createShader(GL_VERTEX_SHADER))
            GLuint fragmentShader = GL_CMD(createShader(GL_FRAGMENT_SHADER))
            String vertextShaderString(vertexShaderSource);
            String fragmenttshaderString(fragmentShaderSource);
            GL_CMD(shaderSource(vertexShader, vertextShaderString))
            GL_CMD(shaderSource(fragmentShader, fragmenttshaderString))
            GLuint programID = glCreateProgram();
            GL_CMD(compileShader(vertexShader))
            GL_CMD(compileShader(fragmentShader))
            GL_CMD(attachShader(programID, vertexShader))
            GL_CMD(attachShader(programID, fragmentShader))
            GL_CMD(linkProgram(programID))
            programs[index].vertexAttrib = GL_CMD(getAttribLocation(programID, "InVertex"))
            programs[index].id = programID;
        }

        ProgramInfo programs[ProgramCount];

        int stencilIndex;

        GlobalGLData()
            : stencilIndex(1)
        { }
    } globalGLData;

    struct DirectlyCompositedImageRepository {
        struct Entry {
            GLuint texture;
            int refCount;
        };
        typedef HashMap<ImageUID, Entry> ImageTextureMap;
        ImageTextureMap imageToTexture;

        GraphicsContext3D* m_context3D;

        GLuint findOrCreate(ImageUID image, bool& found)
        {
            ImageTextureMap::iterator it = imageToTexture.find(image);
            found = false;
            if (it != imageToTexture.end()) {
                it->second.refCount++;
                found = true;
                return it->second.texture;
            }
            Entry entry;
            entry.texture = GL_CMD(createTexture())
            entry.refCount = 1;
            imageToTexture.add(image, entry);
            return entry.texture;
        }

        bool deref(ImageUID image)
        {
            HashMap<ImageUID, Entry>::iterator it = imageToTexture.find(image);
            if (it != imageToTexture.end()) {
                if (it->second.refCount < 2) {
                    imageToTexture.remove(it);
                    return false;
                }
            }
            return true;
        }

        void setGraphicsContext3D(GraphicsContext3D* context3D) { m_context3D = context3D; }

        DirectlyCompositedImageRepository()
            : m_context3D(0)
        {
        }

        ~DirectlyCompositedImageRepository()
        {
            for (ImageTextureMap::iterator it = imageToTexture.begin(); it != imageToTexture.end(); ++it) {
                GLuint texture = it->second.texture;
                if (texture)
                    GL_CMD(deleteTexture(texture));
            }

        }
    } directlyCompositedImages;

    TextureMapperGLData(GraphicsContext3D* context3D)
        : currentProgram(TextureMapperGLData::GlobalGLData::NoProgram)
        , m_context3D(context3D)
    {
        directlyCompositedImages.setGraphicsContext3D(context3D);
    }

    TransformationMatrix projectionMatrix;
    int currentProgram;
    int previousProgram;

    GraphicsContext3D* m_context3D;
};

TextureMapperGLData::GlobalGLData TextureMapperGLData::globalGLData;

class BitmapTextureGL : public BitmapTexture {
public:
    virtual void destroy();
    virtual IntSize size() const;
    virtual bool isValid() const;
    virtual void reset(const IntSize&, bool opaque);
    void bind();
    virtual PlatformGraphicsContext* beginPaint(const IntRect& dirtyRect);
    virtual void endPaint();
    virtual void setContentsToImage(Image*);

    ~BitmapTextureGL() { destroy(); }
    virtual uint32_t id() const { return m_id; }
    inline bool isOpaque() const { return m_opaque; }
    inline FloatSize relativeSize() const { return m_relativeSize; }
    void setTextureMapper(TextureMapperEvasGL* texmap)
    {
        m_textureMapper = texmap;
        m_context3D = m_textureMapper ? m_textureMapper->graphicsContext3D() : 0;
    }

    virtual void updateContents(PixelFormat, const IntRect& targetRect, void* bits);

    void pack()
    {
        // This is currently a stub.
        if (isPacked())
            return;
        m_isPacked = true;
    }

    void unpack()
    {
        // This is currently a stub.
        if (!isPacked())
            return;
        m_isPacked = false;
    }

    bool isPacked() const
    {
        return m_isPacked;
    }

    virtual const void* bufferData() const
    {
        return m_buffer->data();
    }

private:
    GLuint m_id;
    ImageUID m_imageUID;
    FloatSize m_relativeSize;
    bool m_opaque;
    IntSize m_textureSize;
    RefPtr<RGBA32PremultimpliedBuffer> m_buffer;
    IntRect m_dirtyRect;
    GLuint m_fbo;
    GLuint m_rbo;
    IntSize m_actualSize;
    bool m_surfaceNeedsReset;
    bool m_isPacked;
    TextureMapperEvasGL* m_textureMapper;
    GraphicsContext3D* m_context3D;
    BitmapTextureGL()
        : m_id(0)
        , m_imageUID(0)
        , m_opaque(false)
        , m_fbo(0)
        , m_rbo(0)
        , m_surfaceNeedsReset(true)
        , m_textureMapper(0)
    {
    }

    friend class TextureMapperEvasGL;
};

static inline TransformationMatrix createProjectionMatrix(const IntSize& size, bool flip)
{
    const float near = 9999999;
    const float far = -99999;

    return TransformationMatrix(2.0 / float(size.width()), 0, 0, 0,
                                0, (flip ? -2.0 : 2.0) / float(size.height()), 0, 0,
                                0, 0, -2.f / (far - near), 0,
                                -1, flip ? 1 : -1, -(far + near) / (far - near), 1);
}

#define TEXMAP_GET_SHADER_VAR_LOCATION(prog, var) \
    if (TextureMapperGLData::globalGLData.getUniformLocation(m_context3D, TextureMapperGLData::globalGLData.prog##Program, TextureMapperGLData::globalGLData.var##Variable, #var) < 0) \
            printf("Couldn't find variable "#var" in program "#prog"\n");

#define TEXMAP_BUILD_SHADER(program) \
    TextureMapperGLData::globalGLData.createShaderProgram(m_context3D, vertexShaderSource##program, fragmentShaderSource##program, TextureMapperGLData::globalGLData.program##Program);

TextureMapperEvasGL::TextureMapperEvasGL(GraphicsContext3D* context3D)
    : m_data(new TextureMapperGLData(context3D))
    , m_context3D(context3D)
{
}

void TextureMapperEvasGL::initializeShaders()
{
    static bool shadersCompiled = false;
    if (shadersCompiled)
        return;
    shadersCompiled = true;
#ifndef TEXMAP_OPENGL_ES_2
#define OES2_PRECISION_DEFINITIONS \
    "#define lowp\n#define highp\n"
#else
#define OES2_PRECISION_DEFINITIONS
#endif

    const char* fragmentShaderSourceOpacityAndMask =
            OES2_PRECISION_DEFINITIONS
"               uniform sampler2D SourceTexture, MaskTexture;                       \n"
"               uniform lowp float Opacity;                                         \n"
"               varying highp vec2 OutTexCoordSource, OutTexCoordMask;              \n"
"               void main(void)                                                     \n"
"               {                                                                   \n"
"                   lowp vec4 color = texture2D(SourceTexture, OutTexCoordSource);  \n"
"                   lowp vec4 maskColor = texture2D(MaskTexture, OutTexCoordMask);  \n"
"                   lowp float o = Opacity * maskColor.a;                           \n"
"                   gl_FragColor = vec4(color.rgb * o, color.a * o);                \n"
"               }                                                                   \n";

    const char* vertexShaderSourceOpacityAndMask =
            OES2_PRECISION_DEFINITIONS
"               uniform mat4 InMatrix, InSourceMatrix, InMaskMatrix;            \n"
"               attribute vec4 InVertex;                                        \n"
"               varying highp vec2 OutTexCoordSource, OutTexCoordMask;          \n"
"               void main(void)                                                 \n"
"               {                                                               \n"
"                   OutTexCoordSource = vec2(InSourceMatrix * InVertex);        \n"
"                   OutTexCoordMask = vec2(InMaskMatrix * InVertex);            \n"
"                   gl_Position = InMatrix * InVertex;                          \n"
"               }                                                               \n";

    const char* fragmentShaderSourceSimple =
            OES2_PRECISION_DEFINITIONS
"               uniform sampler2D SourceTexture;                                    \n"
"               uniform lowp float Opacity;                                         \n"
"               varying highp vec2 OutTexCoordSource;                               \n"
"               void main(void)                                                     \n"
"               {                                                                   \n"
"                   lowp vec4 color = texture2D(SourceTexture, OutTexCoordSource);  \n"
"                   gl_FragColor = vec4(color.rgb * Opacity, color.a * Opacity);    \n"
"               }                                                                   \n";

    const char* vertexShaderSourceSimple =
            OES2_PRECISION_DEFINITIONS
"               uniform mat4 InMatrix, InSourceMatrix;                      \n"
"               attribute vec4 InVertex;                                    \n"
"               varying highp vec2 OutTexCoordSource;                       \n"
"               void main(void)                                             \n"
"               {                                                           \n"
"                   OutTexCoordSource = vec2(InSourceMatrix * InVertex);    \n"
"                   gl_Position = InMatrix * InVertex;                      \n"
"               }                                                           \n";

    const char* fragmentShaderSourceClip =
"               void main(void) { gl_FragColor = vec4(0.0, 0.0, 0.0, 0.0); }                                ";

    const char* vertexShaderSourceClip =
"               uniform mat4 InMatrix;                                      \n"
"               attribute vec4 InVertex;                                    \n"
"               void main(void) { gl_Position = InMatrix * InVertex; }      ";


    TEXMAP_BUILD_SHADER(Simple)
    TEXMAP_BUILD_SHADER(OpacityAndMask)
    TEXMAP_BUILD_SHADER(Clip)

    TEXMAP_GET_SHADER_VAR_LOCATION(OpacityAndMask, InMatrix)
    TEXMAP_GET_SHADER_VAR_LOCATION(OpacityAndMask, InSourceMatrix)
    TEXMAP_GET_SHADER_VAR_LOCATION(OpacityAndMask, InMaskMatrix)
    TEXMAP_GET_SHADER_VAR_LOCATION(OpacityAndMask, SourceTexture)
    TEXMAP_GET_SHADER_VAR_LOCATION(OpacityAndMask, MaskTexture)
    TEXMAP_GET_SHADER_VAR_LOCATION(OpacityAndMask, Opacity)

    TEXMAP_GET_SHADER_VAR_LOCATION(Simple, InSourceMatrix)
    TEXMAP_GET_SHADER_VAR_LOCATION(Simple, InMatrix)
    TEXMAP_GET_SHADER_VAR_LOCATION(Simple, SourceTexture)
    TEXMAP_GET_SHADER_VAR_LOCATION(Simple, Opacity)

    TEXMAP_GET_SHADER_VAR_LOCATION(Clip, InMatrix)
}

void TextureMapperEvasGL::beginPainting()
{
//    GL_CMD(getIntegerv(GL_CURRENT_PROGRAM, &m_data->previousProgram))
    GL_CMD(clearStencil(0))
    GL_CMD(clearColor(0, 0, 0, 0))
    GL_CMD(clear(GL_STENCIL_BUFFER_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT))

    bindSurface(0);
    initializeShaders();
}

void TextureMapperEvasGL::endPainting()
{
//    GL_CMD(clearStencil(1))
//    GL_CMD(clear(GL_STENCIL_BUFFER_BIT))
//    GL_CMD(useProgram(m_data->previousProgram))
}


void TextureMapperEvasGL::drawTexture(const BitmapTexture& texture, const FloatRect& targetRect, const TransformationMatrix& matrix, float opacity, const BitmapTexture* mask)
{
    if (!texture.isValid())
        return;

    const BitmapTextureGL& textureGL = static_cast<const BitmapTextureGL&>(texture);
    drawTexture(textureGL.id(), textureGL.isOpaque(), textureGL.relativeSize(), targetRect, matrix, opacity, mask, false);
}

void TextureMapperEvasGL::drawTexture(uint32_t texture, bool opaque, const FloatSize& relativeSize, const FloatRect& targetRect, const TransformationMatrix& modelViewMatrix, float opacity, const BitmapTexture* maskTexture, bool flip)
{
    TextureMapperGLData::GlobalGLData::ShaderProgramIndex program;
    if (maskTexture)
        program = TextureMapperGLData::GlobalGLData::OpacityAndMaskProgram;
    else
        program = TextureMapperGLData::GlobalGLData::SimpleProgram;

    const TextureMapperGLData::GlobalGLData::ProgramInfo& programInfo = data().globalGLData.programs[program];
    GL_CMD(useProgram(programInfo.id))
    data().currentProgram = program;
    GL_CMD(enableVertexAttribArray(programInfo.vertexAttrib))
    GL_CMD(activeTexture(GL_TEXTURE0))
    GL_CMD(bindTexture(GL_TEXTURE_2D, texture))
    GL_CMD(bindBuffer(GL_ARRAY_BUFFER, 0))

    // hyowon : how convert glVertexAttribPointer() to GraphicsContext3D::vertexAttribPointer()
    const GLfloat unitRect[] = {0, 0, 1, 0, 1, 1, 0, 1};
//    GL_CMD(vertexAttribPointer(programInfo.vertexAttrib, 2, GL_FLOAT, GL_FALSE, 0, (GC3Dintptr)unitRect))
    glVertexAttribPointer(programInfo.vertexAttrib, 2, GL_FLOAT, GL_FALSE, 0, unitRect);

    TransformationMatrix matrix = TransformationMatrix(data().projectionMatrix).multiply(modelViewMatrix).multiply(TransformationMatrix(
            targetRect.width(), 0, 0, 0,
            0, targetRect.height(), 0, 0,
            0, 0, 1, 0,
            targetRect.x(), targetRect.y(), 0, 1));

    GC3Dfloat m4[] = {
        matrix.m11(), matrix.m12(), matrix.m13(), matrix.m14(),
        matrix.m21(), matrix.m22(), matrix.m23(), matrix.m24(),
        matrix.m31(), matrix.m32(), matrix.m33(), matrix.m34(),
        matrix.m41(), matrix.m42(), matrix.m43(), matrix.m44()
    };
    GC3Dfloat m4src[] = {relativeSize.width(), 0, 0, 0,
                         0, relativeSize.height() * (flip ? -1 : 1), 0, 0,
                         0, 0, 1, 0,
                         0, flip ? relativeSize.height() : 0, 0, 1};

    GL_CMD(uniformMatrix4fv(programInfo.vars[TextureMapperGLData::GlobalGLData::InMatrixVariable], GL_FALSE, m4, 1))
    GL_CMD(uniformMatrix4fv(programInfo.vars[TextureMapperGLData::GlobalGLData::InSourceMatrixVariable], GL_FALSE, m4src, 1))
    GL_CMD(uniform1i(programInfo.vars[TextureMapperGLData::GlobalGLData::SourceTextureVariable], 0))
    GL_CMD(uniform1f(programInfo.vars[TextureMapperGLData::GlobalGLData::OpacityVariable], opacity))

    if (maskTexture && maskTexture->isValid()) {
        const BitmapTextureGL* maskTextureGL = static_cast<const BitmapTextureGL*>(maskTexture);
        GL_CMD(activeTexture(GL_TEXTURE1))
        GL_CMD(bindTexture(GL_TEXTURE_2D, maskTextureGL->id()))
        GC3Dfloat m4mask[] = {maskTextureGL->relativeSize().width(), 0, 0, 0,
                                         0, maskTextureGL->relativeSize().height(), 0, 0,
                                         0, 0, 1, 0,
                                         0, 0, 0, 1};
        GL_CMD(uniformMatrix4fv(programInfo.vars[TextureMapperGLData::GlobalGLData::InMaskMatrixVariable], GL_FALSE, m4mask, 1));
        GL_CMD(uniform1i(programInfo.vars[TextureMapperGLData::GlobalGLData::MaskTextureVariable], 1))
        GL_CMD(activeTexture(GL_TEXTURE0))
    }

    if (opaque && opacity > 0.99 && !maskTexture) {
        GL_CMD(disable(GL_BLEND))
    }
    else {
        GL_CMD(blendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA))
        GL_CMD(enable(GL_BLEND))
    }

    GL_CMD(disable(GL_DEPTH_TEST))
    GL_CMD(drawArrays(GL_TRIANGLE_FAN, 0, 4))
    GL_CMD(disableVertexAttribArray(programInfo.vertexAttrib))
}

const char* TextureMapperEvasGL::type() const
{
    return "OpenGL";
}

void BitmapTextureGL::reset(const IntSize& newSize, bool opaque)
{
    BitmapTexture::reset(newSize, opaque);
    m_imageUID = 0;
    IntSize newTextureSize = nextPowerOfTwo(newSize);
    bool justCreated = false;
    if (!m_id) {
        m_id = GL_CMD(createTexture())
        justCreated = true;
    }

    if (justCreated || newTextureSize.width() > m_textureSize.width() || newTextureSize.height() > m_textureSize.height()) {
        m_textureSize = newTextureSize;
        GL_CMD(bindTexture(GL_TEXTURE_2D, m_id))
        GL_CMD(texParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR))
        GL_CMD(texParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR))
        GL_CMD(texParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE))
        GL_CMD(texParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE))
        GL_CMD(texImage2D(GL_TEXTURE_2D, 0, GL_RGBA, m_textureSize.width(), m_textureSize.height(), 0, GL_RGBA, GL_UNSIGNED_BYTE, 0))
    }
    m_actualSize = newSize;
    m_relativeSize = FloatSize(float(newSize.width()) / m_textureSize.width(), float(newSize.height()) / m_textureSize.height());
    m_opaque = opaque;
    m_surfaceNeedsReset = true;
}

PlatformGraphicsContext* BitmapTextureGL::beginPaint(const IntRect& dirtyRect)
{
    m_buffer = RGBA32PremultimpliedBuffer::create();
    m_dirtyRect = dirtyRect;
    return m_buffer->beginPaint(dirtyRect, m_opaque);
}

void BitmapTextureGL::endPaint()
{
    if (!m_buffer)
        return;

    m_buffer->endPaint();
    GL_CMD(bindTexture(GL_TEXTURE_2D, m_id))
    GL_CMD(texSubImage2D(GL_TEXTURE_2D, 0, m_dirtyRect.x(), m_dirtyRect.y(), m_dirtyRect.width(), m_dirtyRect.height(), GL_RGBA, GL_UNSIGNED_BYTE, m_buffer->data()))
    m_buffer.clear();
}

#ifdef TEXMAP_OPENGL_ES_2
static void swizzleBGRAToRGBA(uint32_t* data, const IntSize& size)
{
    int width = size.width();
    int height = size.height();
    for (int y = 0; y < height; y) {
        uint32_t* p = data + y * width;
        for (int x = 0; x < width; x)
            p[x] = ((p[x] << 16) & 0xff0000) | ((p[x] >> 16) & 0xff) | (p[x] & 0xff00ff00);
    }
}
#endif

void BitmapTextureGL::updateContents(PixelFormat pixelFormat, const IntRect& rect, void* bits)
{
    GL_CMD(bindTexture(GL_TEXTURE_2D, m_id))
#ifdef TEXMAP_OPENGL_ES_2
    bool shouldSwizzle = false;
#endif

    GLint glFormat = GL_RGBA;
    switch (pixelFormat) {
    case RGBAFormat:
        glFormat = GL_RGBA;
        break;
    case RGBFormat:
        glFormat = GL_RGB;
        break;
    case BGRAFormat:
#ifdef TEXMAP_OPENGL_ES_2
        shouldSwizzle = true;
        glFormat = GL_RGBA;
#else
        glFormat = GL_BGRA;
#endif
        break;
    case BGRFormat:
#ifdef TEXMAP_OPENGL_ES_2
        shouldSwizzle = true;
        glFormat = GL_RGB;
#else
        glFormat = GL_BGR;
#endif
         break;
    }

#ifdef TEXMAP_OPENGL_ES_2
    if (shouldSwizzle)
        swizzleBGRAToRGBA(static_cast<uint32_t*>(bits), rect.size());
#endif
    GL_CMD(texSubImage2D(GL_TEXTURE_2D, 0, rect.x(), rect.y(), rect.width(), rect.height(), glFormat, GL_UNSIGNED_BYTE, bits))
}

void BitmapTextureGL::setContentsToImage(Image* image)
{
    ImageUID uid = image ? uidForImage(image) : 0;
    if (!image || !uid) {
        if (m_imageUID)
            destroy();
        return;
    }

    if (uid == m_imageUID)
        return;
    bool found = false;
    GLuint newTextureID = m_textureMapper->data().directlyCompositedImages.findOrCreate(uid, found);
    if (newTextureID != m_id) {
        m_imageUID = uid;
        destroy();
        m_id = newTextureID;
        reset(image->size(), false);
        if (!found) {
            GraphicsContext context(beginPaint(IntRect(0, 0, m_textureSize.width(), m_textureSize.height())));
            context.drawImage(image, ColorSpaceDeviceRGB, IntPoint(0, 0), CompositeCopy);
            endPaint();
        }
    }
}

void BitmapTextureGL::bind()
{
    int& stencilIndex = TextureMapperGLData::globalGLData.stencilIndex;
    if (m_surfaceNeedsReset || !m_fbo) {
        if (!m_fbo) {
            m_fbo = GL_CMD(createFramebuffer())
        }
        if (!m_rbo) {
            m_rbo = GL_CMD(createRenderbuffer())
        }
        GL_CMD(bindRenderbuffer(GL_RENDERBUFFER, m_rbo))
#ifdef TEXMAP_OPENGL_ES_2
        GL_CMD(renderbufferStorage(GL_RENDERBUFFER, GL_STENCIL_INDEX8, m_textureSize.width(), m_textureSize.height()))
#else
        GL_CMD(renderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_STENCIL, m_textureSize.width(), m_textureSize.height()))
#endif
        GL_CMD(bindFramebuffer(GL_FRAMEBUFFER, m_fbo))
        GL_CMD(bindTexture(GL_TEXTURE_2D, 0))
        GL_CMD(bindRenderbuffer(GL_RENDERBUFFER, 0))
        GL_CMD(framebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, id(), 0))
        GL_CMD(framebufferRenderbuffer(GL_FRAMEBUFFER, GL_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_rbo))
#ifndef TEXMAP_OPENGL_ES_2
        GL_CMD(framebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, m_rbo));
#endif
        GL_CMD(clearColor(0, 0, 0, 0))
        GL_CMD(clearStencil(stencilIndex - 1))
        GL_CMD(clear(GL_STENCIL_BUFFER_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT))
        m_surfaceNeedsReset = false;
    } else
        GL_CMD(bindFramebuffer(GL_FRAMEBUFFER, m_fbo))

    GL_CMD(stencilOp(GL_KEEP, GL_KEEP, GL_KEEP));
    GL_CMD(stencilFunc(stencilIndex > 1 ? GL_GEQUAL : GL_ALWAYS, stencilIndex - 1, stencilIndex - 1));
    GL_CMD(viewport(0, 0, size().width(), size().height()))
    m_textureMapper->data().projectionMatrix = createProjectionMatrix(size(), false);
    GL_CMD(disable(GL_SCISSOR_TEST));
}

void BitmapTextureGL::destroy()
{
    if (m_id && (!m_imageUID || !m_textureMapper->data().directlyCompositedImages.deref(m_imageUID)))
        GL_CMD(deleteTexture(m_id))

    if (m_fbo)
        GL_CMD(deleteFramebuffer(m_fbo))

    if (m_rbo)
        GL_CMD(deleteRenderbuffer(m_rbo))

    m_fbo = 0;
    m_id = 0;
    m_textureSize = IntSize();
    m_relativeSize = FloatSize(1, 1);
}

bool BitmapTextureGL::isValid() const
{
    return m_id;
}

IntSize BitmapTextureGL::size() const
{
    return m_textureSize;
}

TextureMapperEvasGL::~TextureMapperEvasGL()
{
    delete m_data;
}

void TextureMapperEvasGL::bindSurface(BitmapTexture *surfacePointer)
{
    BitmapTextureGL* surface = static_cast<BitmapTextureGL*>(surfacePointer);

    if (!surface) {
        GL_CMD(bindFramebuffer(GL_FRAMEBUFFER, 0))
        data().projectionMatrix = createProjectionMatrix(viewportSize(), true).multiply(transform());
        GL_CMD(stencilFunc(data().globalGLData.stencilIndex > 1 ? GL_EQUAL : GL_ALWAYS, data().globalGLData.stencilIndex - 1, data().globalGLData.stencilIndex - 1))
        GL_CMD(stencilOp(GL_KEEP, GL_KEEP, GL_KEEP))
        GL_CMD(viewport(0, 0, viewportSize().width(), viewportSize().height()))
        return;
    }

    surface->bind();
}

void TextureMapperEvasGL::beginClip(const TransformationMatrix& modelViewMatrix, const FloatRect& targetRect)
{
    TextureMapperGLData::GlobalGLData::ShaderProgramIndex program = TextureMapperGLData::GlobalGLData::ClipProgram;
    const TextureMapperGLData::GlobalGLData::ProgramInfo& programInfo = data().globalGLData.programs[program];
    GL_CMD(useProgram(programInfo.id))
    GL_CMD(enableVertexAttribArray(programInfo.vertexAttrib))
    // hyowon : how convert glVertexAttribPointer() to GraphicsContext3D::vertexAttribPointer()
    const GLfloat unitRect[] = {0, 0, 1, 0, 1, 1, 0, 1};
//    GL_CMD(vertexAttribPointer(programInfo.vertexAttrib, 2, GL_FLOAT, GL_FALSE, 0, (GC3Dintptr)unitRect))
    glVertexAttribPointer(programInfo.vertexAttrib, 2, GL_FLOAT, GL_FALSE, 0, unitRect);

    TransformationMatrix matrix = TransformationMatrix(data().projectionMatrix)
            .multiply(modelViewMatrix)
            .multiply(TransformationMatrix(targetRect.width(), 0, 0, 0,
                0, targetRect.height(), 0, 0,
                0, 0, 1, 0,
                targetRect.x(), targetRect.y(), 0, 1));

    GC3Dfloat m4[] = {
        matrix.m11(), matrix.m12(), matrix.m13(), matrix.m14(),
        matrix.m21(), matrix.m22(), matrix.m23(), matrix.m24(),
        matrix.m31(), matrix.m32(), matrix.m33(), matrix.m34(),
        matrix.m41(), matrix.m42(), matrix.m43(), matrix.m44()
    };

    int& stencilIndex = data().globalGLData.stencilIndex;

    GL_CMD(uniformMatrix4fv(programInfo.vars[TextureMapperGLData::GlobalGLData::InMatrixVariable], GL_FALSE, m4, 1))
    GL_CMD(enable(GL_STENCIL_TEST))
    GL_CMD(stencilFunc(GL_NEVER, stencilIndex, stencilIndex))
    GL_CMD(stencilOp(GL_REPLACE, GL_REPLACE, GL_REPLACE))
    GL_CMD(stencilMask(0xff & ~(stencilIndex - 1)))
    GL_CMD(drawArrays(GL_TRIANGLE_FAN, 0, 4))
    GL_CMD(stencilOp(GL_KEEP, GL_KEEP, GL_KEEP))
    stencilIndex <<= 1;
    glStencilFunc(stencilIndex > 1 ? GL_EQUAL : GL_ALWAYS, stencilIndex - 1, stencilIndex - 1);
}

void TextureMapperEvasGL::endClip()
{
    data().globalGLData.stencilIndex >>= 1;
    GL_CMD(stencilFunc(data().globalGLData.stencilIndex > 1 ? GL_EQUAL : GL_ALWAYS, data().globalGLData.stencilIndex - 1, data().globalGLData.stencilIndex - 1));
}

PassRefPtr<BitmapTexture> TextureMapperEvasGL::createTexture()
{
    BitmapTextureGL* texture = new BitmapTextureGL();
    texture->setTextureMapper(this);
    return adoptRef(texture);
}

PassOwnPtr<TextureMapperEvasGL> TextureMapperEvasGL::create(GraphicsContext3D* context3D)
{
    return adoptPtr(new TextureMapperEvasGL(context3D));
}


class RGBA32PremultimpliedBufferCairo : public RGBA32PremultimpliedBuffer {
public:
    RGBA32PremultimpliedBufferCairo()
    : m_context(0)
    , m_cairoContext(0)
    , m_cairoSurface(0)
    { }

    virtual ~RGBA32PremultimpliedBufferCairo()
    {
        if (m_cairoContext) {
            cairo_destroy(m_cairoContext);
            m_cairoContext = 0;
        }
        if (m_cairoSurface) {
            cairo_surface_destroy(m_cairoSurface);
            m_cairoSurface = 0;
        }
        if (m_context) {
            delete m_context;
            m_context = 0;
        }
    }

    virtual PlatformGraphicsContext* beginPaint(const IntRect& dirtyRect, bool opaque)
    {
        // m_image is only using during paint, it's safe to override it.
        m_cairoSurface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, dirtyRect.width(), dirtyRect.height());
        cairo_status_t cairoStatus = cairo_surface_status(m_cairoSurface);
        if (cairoStatus != CAIRO_STATUS_SUCCESS) {
            m_cairoSurface = 0;
            return 0;
        }

        m_cairoContext = cairo_create(m_cairoSurface);
        cairoStatus = cairo_status(m_cairoContext);
        if (cairoStatus != CAIRO_STATUS_SUCCESS) {
            cairo_surface_destroy(m_cairoSurface);
            m_cairoSurface = 0;
            m_cairoContext = 0;
            return 0;
        }

        cairo_save(m_cairoContext);
        cairo_translate(m_cairoContext, -dirtyRect.x(), -dirtyRect.y());

        m_context = new PlatformContextCairo(m_cairoContext);
        return m_context;
    }

    virtual void endPaint() { cairo_restore(m_cairoContext); }

    virtual const void* data() const { return cairo_image_surface_get_data(m_cairoSurface); }

private:
    PlatformContextCairo* m_context;
    cairo_t* m_cairoContext;
    cairo_surface_t* m_cairoSurface;
};

PassRefPtr<RGBA32PremultimpliedBuffer> RGBA32PremultimpliedBuffer::create()
{
    return adoptRef(new RGBA32PremultimpliedBufferCairo());
}

uint64_t uidForImage(Image* image)
{
    // hyowon: ID?
    return (uint64_t)image->nativeImageForCurrentFrame();
}

};

#endif
