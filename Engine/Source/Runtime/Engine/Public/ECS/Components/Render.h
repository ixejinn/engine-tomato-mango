#ifndef MANGO_RENDER_H
#define MANGO_RENDER_H

#include <glm/vec4.hpp>
#include "Resource/ResourceFwd.h"
#include "Resource/AssetHash.h"
#include "Resource/Render/Mesh.h"
#include "Resource/Render/Shader.h"
#include "Resource/Render/Texture.h"
#include "Render/SortKey.h"
#include "Render/BlendMode.h"

namespace tomato
{
    struct RenderComponent
    {
        glm::vec4 color{1.f, 1.f, 1.f, 1.f};

        AssetID mesh   {GetAssetID(Mesh::GetPrimitiveName(Mesh::Primitive::Cube))};
        AssetID shader {GetAssetID(Shader::PrimitiveName)};
        AssetID texture{GetAssetID(Texture::PrimitiveName)};

        RenderPriority priority{RenderPriority::Opaque};
        BlendMode blendMode{BlendMode::Opaque};

        bool doubleSided{false};
    };

    struct StencilComponent
    {
        // 스텐실 테스트: (ref & readMask) func (버퍼 & readMask)
        // 새 버퍼 값:   (버퍼 & ~writeMask) | (ref & writeMask)
        GLenum func{GL_ALWAYS};
        uint8_t readMask{0};    // 스텐실 테스트에서 검사할 비트
        uint8_t writeMask{0};   // 스텐실 테스트와 깊이 테스트를 통과하면 버퍼에 쓸 비트
        uint8_t ref{0};         // 1) 테스트: readMask에서 버퍼와 비교할 값 2) 쓰기: writeMask 비트에 쓸 값
    };
    // func = GL_EQUAL:    readMask의 비트가 "모두" ref와 "같으면" 통과
    // func = GL_NOTEQUAL: readMask의 비트 중 "하나라도" ref와 "다르면" 통과

    // ***** 스텐실 컴포넌트 사용 예시
    // 1. 0000 1000을 켜기만 하는 오브젝트
    //   func = GL_ALWAYS,   readMask = 0000 0000, writeMask = 0000 1000, ref = 0000 1000
    // 2. 0000 1000이 버퍼에 켜져 있으면 스텐실 테스트를 통과하는 오브젝트
    //   func = GL_EQUAL,    readMask = 0000 1000, writeMask = 0000 0000, ref = 0000 1000
    // 3. 0000 1000이 버퍼에 꺼져 있으면 스텐실 테스트를 통과하는 오브젝트
    //   func = GL_EQUAL,    readMask = 0000 1000, writeMask = 0000 0000, ref = 0000 0000
    // 4. 0000 1000이 버퍼에 꺼져 있으면 스텐실 테스트를 통과하고 그 자리 비트를 켜는 오브젝트
    //   func = GL_NOTEQUAL, readMask = 0000 1000, writeMask = 0000 1000, ref = 0000 1000
    // 5. 0000 1000이 버퍼에 켜져 있으면 스텐실 테스트를 통과하고 그 자리 비트를 다시 지우는 오브젝트
    //   func = GL_NOTEQUAL, readMask = 0000 1000, writeMask = 0000 1000, ref = 0000 0000(writeMask의 해당 비트 자리에 0을 씀)
    // 7. 0000 1000이 버퍼에 켜져 있으면 스텐실 테스트를 통과하고 0001 0000을 켜는 오브젝트
    //   func = GL_EQUAL,    readMask = 0000 1000, writeMask = 0001 0000, ref = 0001 1000
    // 8. 0000 1000은 켜져 있고, 0001 0000은 꺼져 있으면 스텐실 테스트를 통과하는 오브젝트
    //   func = GL_EQUAL,    readMask = 0001 1000, writeMask = 0000 0000, ref = 0000 1000
    // 9. 0000 1000 또는 0001 0000이 켜져 있으면 스텐실 테스트를 통과하는 오브젝트
    //   func = GL_NOTEQUAL, readMask = 0001 1000, writeMask = 0000 0000, ref = 0000 0000

    struct StencilFuncMeta
    {
        uint32_t func;
        const char* name;
    };

    inline constexpr StencilFuncMeta StencilFuncMetas[]
    {
        {GL_ALWAYS, "Always"},
        {GL_NEVER, "Never"},
        {GL_EQUAL, "Equal"},
        {GL_NOTEQUAL, "NotEqual"}
    };
}

#endif //MANGO_RENDER_H