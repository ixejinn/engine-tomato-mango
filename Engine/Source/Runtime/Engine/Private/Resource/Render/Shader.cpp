#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
#include <algorithm>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Resource/Render/Shader.h"
#include "Resource/AssetRegistry.h"
#include "Resource/PathManager.h"
#include "Utils/Bitmask/BitmaskOperators.h"
#include "Utils/Logger.h"

namespace
{
    /**
     * 셰이더 파일을 읽고, #include "다른 파일" 줄은 "다른 파일"의 내용으로 치환한다.
     * @param files 읽은 파일 목록 (목록의 인덱스를 에러 메시지에 표시하기 위함)
     * @warning #include로 상호 참조하면 무한 루프 발생
     * @warning #include할 파일 이름은 ""로 감쌀 것
     */
    std::string LoadSource(const std::filesystem::path& path, std::vector<std::filesystem::path>& files)
    {
        std::ifstream file(path);
        if (!file)
            throw std::runtime_error("Failed to open shader: " + path.string());

        const std::string fileIndex = std::to_string(files.size()); // 현재 파일 번호
        files.push_back(path);

        std::string result, line;
        int lineNumber = 0;
        while (std::getline(file, line))
        {
            ++lineNumber;

            if (line.starts_with("#include"))
            {
                const auto begin = line.find('"') + 1;  // 파일이름 첫글자
                const auto end = line.find('"', begin);     // 파일이름의 닫는 따옴표

                // #line (다음 줄의 줄 번호) (파일 번호)
                result += "#line 1 " + std::to_string(files.size()) + "\n";                     // 다음 파일의 번호
                // #include 할 파일 내용을 result에 붙여넣음
                result += LoadSource(path.parent_path() / line.substr(begin, end - begin), files);

                result += "#line " + std::to_string(lineNumber + 1) + " " + fileIndex + "\n";   // 내 파일 번호로 복귀
            }
            else
                result += line + '\n';
        }

        return result;
    }

    using tomato::ShaderFeature;
    using tomato::ShaderFeatureMacros;

    /// source의 #version 줄 바로 아래에 features에 해당하는 #define을 삽입한다.
    void InsertFeatureDefines(std::string& source, const ShaderFeature features)
    {
        if (features == ShaderFeature::None)
            return;

        const auto versionPos = source.find("#version");
        if (versionPos == std::string::npos)
            throw std::runtime_error("Cannot insert shader feature defines: #version not found");

        const auto lineEnd = source.find('\n', versionPos);
        if (lineEnd == std::string::npos)
            throw std::runtime_error("Cannot insert shader feature defines: no line after #version");

        // source 처음부터 #version 직전까지 \n 개수를 세어 #version이 몇 번째 줄인지 찾음
        const auto versionLine =
            std::count(source.begin(), source.begin() + static_cast<std::ptrdiff_t>(versionPos), '\n') + 1;

        std::string defines;
        for (const auto& [feature, name] : ShaderFeatureMacros)
        {
            if (tomato::HasFlag(features, feature))
                defines += std::string("#define ") + name + "\n";
        }
        defines += "#line " + std::to_string(versionLine + 1) + " 0\n"; // root 파일은 0

        // #define 줄의 \n 바로 뒤에 삽입
        source.insert(lineEnd + 1, defines);
    }

    /**
     * 셰이더를 컴파일한다.
     * @return 실패하면 예외를 던진다.
     */
    GLuint CompileShader(GLenum type, const std::filesystem::path& path, const ShaderFeature features)
    {
        std::vector<std::filesystem::path> files;
        std::string source = LoadSource(path, files);
        InsertFeatureDefines(source, features);

        const char* src = source.c_str();

        const GLuint shader = glCreateShader(type);
        glShaderSource(shader, 1, &src, nullptr);
        glCompileShader(shader);

        GLint success = GL_FALSE;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success)
        {
            GLint length = 0;
            glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
            std::string log(length, '\0');
            glGetShaderInfoLog(shader, length, nullptr, log.data());
            glDeleteShader(shader);

            std::string message = "Compile error: " + path.string() + "\n";
            for (int i = 0; i < files.size(); ++i)
                message += " " + std::to_string(i) + " = " + files[i].string() + "\n";

            throw std::runtime_error(message + log);
        }

        return shader;
    }
}

namespace tomato
{
    Shader::Shader(const std::filesystem::path& vsPath, const std::filesystem::path& fsPath,
        const ShaderFeature vsFeats, const ShaderFeature fsFeats)
    {
        Load(vsPath, fsPath, vsFeats, fsFeats);
    }

    Shader::~Shader()
    {
        if (programID_)
            glDeleteProgram(programID_);
    }

    void Shader::Create()
    {
        const auto add = [](const char* name, const std::string& file)
        {
            std::unique_ptr<Shader> shader{new Shader(
                PathManager::RuntimeShader(file + ".vert"),
                PathManager::RuntimeShader(file + ".frag"))};
            AssetRegistry<Shader>::GetInstance().Register(name, std::move(shader));
        };

        const auto add_options = [](const char* name, const std::string& vsFile, const std::string& fsFile, const ShaderFeature vsFeats, const ShaderFeature fsFeats)
        {
            std::unique_ptr<Shader> shader{new Shader(
                PathManager::RuntimeShader(vsFile + ".vert"),
                PathManager::RuntimeShader(fsFile + ".frag"),
                vsFeats, fsFeats)};
            AssetRegistry<Shader>::GetInstance().Register(name, std::move(shader));
        };

        add(PrimitiveName, "shader");
        add_options(PrimitiveUnlitName, "shader", "shader", ShaderFeature::None, ShaderFeature::Unlit);
        add("SkyboxShader", "skybox");
        // add("ParticleShader", "billboarding");
        add_options("ParticleShader", "billboarding", "shader", ShaderFeature::None, ShaderFeature::Unlit);
        add("FontShader", "text");
        add("UIShader", "ui");
    }

    void Shader::Use() const
    {
        glUseProgram(programID_);
    }

    void Shader::SetUniformBool(const char* name, bool value) const
    {
        SetUniformInt(name, static_cast<int>(value));
    }

    void Shader::SetUniformInt(const char* name, int value) const
    {
        glProgramUniform1i(programID_, glGetUniformLocation(programID_, name), value);
    }

    void Shader::SetUniformFloat(const char* name, float value) const
    {
        glProgramUniform1f(programID_, glGetUniformLocation(programID_, name), value);
    }

    void Shader::SetUniformVec3(const char* name, float v0, float v1, float v2) const
    {
        glProgramUniform3f(programID_, glGetUniformLocation(programID_, name), v0, v1, v2);
    }

    void Shader::SetUniformVec3(const char* name, glm::vec3 value) const
    {
        glProgramUniform3fv(programID_, glGetUniformLocation(programID_, name), 1, glm::value_ptr(value));
    }

    void Shader::SetUniformVec4(const char* name, float v0, float v1, float v2, float v3) const
    {
        glProgramUniform4f(programID_, glGetUniformLocation(programID_, name), v0, v1, v2, v3);
    }

    void Shader::SetUniformVec4(const char* name, glm::vec4 value) const
    {
        glProgramUniform4fv(programID_, glGetUniformLocation(programID_, name), 1, glm::value_ptr(value));
    }

    void Shader::SetUniformMat3(const char* name, glm::mat3 value) const
    {
        glProgramUniformMatrix3fv(programID_, glGetUniformLocation(programID_, name), 1, GL_FALSE, glm::value_ptr(value));
    }

    void Shader::SetUniformMat4(const char* name, glm::mat4 value) const
    {
        glProgramUniformMatrix4fv(programID_, glGetUniformLocation(programID_, name), 1, GL_FALSE, glm::value_ptr(value));
    }

    void Shader::Load(const std::filesystem::path& vsPath, const std::filesystem::path& fsPath,
        const ShaderFeature vsFeats, const ShaderFeature fsFeats)
    {
        GLuint vs = 0;
        GLuint fs = 0;

        try
        {
            vs = CompileShader(GL_VERTEX_SHADER, vsPath, vsFeats);
            fs = CompileShader(GL_FRAGMENT_SHADER, fsPath, fsFeats);

            // link shaders
            programID_ = glCreateProgram();
            glAttachShader(programID_, vs);
            glAttachShader(programID_, fs);
            glLinkProgram(programID_);

            GLint success = GL_FALSE;
            glGetProgramiv(programID_, GL_LINK_STATUS, &success);
            if (!success)
            {
                GLint length = 0;
                glGetProgramiv(programID_, GL_INFO_LOG_LENGTH, &length);    // 에러 메시지 길이
                std::string log(length, '\0');  // \0으로 length 만큼 채운 빈 문자열 생성
                glGetProgramInfoLog(programID_, length, nullptr, log.data());

                throw std::runtime_error("Link error: " + vsPath.string() + " " + fsPath.string() + "\n" + log);
            }
        }
        catch (const std::exception& e)
        {
            TMT_ERR << e.what();

            glDeleteProgram(programID_);
            programID_ = 0;
        }

        // Delete the shaders as they're linked into our program now and no longer necessary
        glDeleteShader(vs);
        glDeleteShader(fs);
    }
}