// NM 0087C870 cGDriver::LoadTextureLevel (GL): orig 433 B
// NM 0087CFC0 cGDriver::TexStageCoord (GL): orig 150 B
// NM 0087DAB0 cGDriver::GetViewport (GL): orig 70 B
// NM 0087DCA0 cGDriver::SwapVertexColors(count,type,indices) (GL): orig 468 B
// The OpenGL driver (GLDriver.h model, names inferred).
#include "GLDriver.h"

namespace nSGLGL
{
extern const GLfloat kEyePlaneS[4];   // 0x00AC34BC
extern const GLfloat kEyePlaneT[4];   // 0x00AC34AC
__forceinline bool IsDXT1(GLint f) { return f <= 0x83F1; }
__forceinline bool IsDXT1b(GLint f) { if (f <= 0x83F1) return true; return false; }

#pragma code_seg(".text$0087C870")
void cGDriver::LoadTextureLevel(uint32_t texture, uint32_t level, uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t format, uint32_t type, uint32_t stride, const void *pixels)
{
    GLint glFormat = kTexFormat[format];
    GLenum glType;
    glType = kType[type];
    GLint texW, texH, internalFormat;
    glGetError();
    glBindTexture(GL_TEXTURE_2D, texture);
    glGetError();
    glGetTexLevelParameteriv(GL_TEXTURE_2D, level, GL_TEXTURE_WIDTH, &texW);
    if (0 == glGetError())
    {
        if (texW)
        {
            glGetTexLevelParameteriv(GL_TEXTURE_2D, level, GL_TEXTURE_HEIGHT, &texH);
            glGetTexLevelParameteriv(GL_TEXTURE_2D, level, GL_TEXTURE_INTERNAL_FORMAT, &internalFormat);
            if (glFormat < 0x83F0 || glFormat > 0x83F3)
            {
                glPixelStorei(GL_UNPACK_ROW_LENGTH, stride);
                if (x > 0 || y > 0 || (GLint)width != texW || (GLint)height != texH)
                {
                    glTexSubImage2D(GL_TEXTURE_2D, level, x, y, width, height, glFormat, glType, pixels);
                }
                else
                {
                    glTexImage2D(GL_TEXTURE_2D, level, internalFormat, width, height, 0, glFormat, glType, pixels);
                }
            }
            else
            {
                int32_t size = ((width + 3) >> 2) * ((height + 3) >> 2) * (IsDXT1b(glFormat) ? 8 : 16);
                if (x > 0 || y > 0 || (GLint)width != texW || (GLint)height != texH)
                {
                    pglCompressedTexSubImage2DARB(GL_TEXTURE_2D, level, x, y, width, height, glFormat, size, pixels);
                }
                else
                {
                    pglCompressedTexImage2DARB(GL_TEXTURE_2D, level, glFormat, width, height, 0, size, pixels);
                }
            }
        }
    }
}
}
#pragma code_seg()
