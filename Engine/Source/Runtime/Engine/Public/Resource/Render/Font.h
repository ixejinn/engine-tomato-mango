#ifndef MANGO_FONT_H
#define MANGO_FONT_H

#include <unordered_map>
#include <glm/vec2.hpp>
#include <ft2build.h>
#include FT_FREETYPE_H

#include "Resource/PathManager.h"

namespace tomato
{
    struct Glyph
    {
        glm::ivec2 size;
        glm::ivec2 bearing;
        unsigned int advance;

        glm::vec2 uvMin;
        glm::vec2 uvMax;

        int atlasIndex;
    };

    /**
     * @class Font
     * @brief Manages FreeType face loading and glyph generation.
     * * Note:
     * - When rendering text, you must use a specialized Font Shader.
     * - A Projection Matrix (e.g., Orthographic) is required to calculate
     * the correct text position on the screen.
     */
    class Font
    {
    public:
         static constexpr const char* PrimitiveName = "SpoqaHanSansNeo-Medium";
         static constexpr const char* DefaultFontPath = "Resources\\Engine\\Assets\\Fonts\\SpoqaHanSansNeo-Medium.ttf";

    private:
        //Font(const char* path = defaultPath);
        Font(const std::filesystem::path& path = DefaultFontPath);

    public:
        ~Font();

        static void Initialize();
        static void Cleanup();
        //static void Create(const char* path = defaultPath);
        static void Create(const std::filesystem::path& path = DefaultFontPath);

        const Glyph& GetGlyph(char32_t codepoint);
        glm::vec2 MeasureText(const std::u32string& text, float size);

    private:
        static FT_Library library_;

        const Glyph& LoadGlyph(char32_t codepoint);

        FT_Face face_;
        uint32_t baseSize_{ 48 };

        std::unordered_map<char32_t, Glyph> glyphs_;
    };
}

#endif //MANGO_FONT_H