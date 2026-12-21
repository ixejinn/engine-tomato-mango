#include <glm/ext.hpp>
#include <glad/glad.h>

#include "Services/Window.h"

#include "Font/TextRenderer.h"
#include "Font/AtlasManager.h"
#include "Resource/AssetRegistry.h"
#include "Resource/Render/Shader.h"
#include "Render/GLStateCache.h"
#include "Utils/Utf.h"
namespace tomato
{
	TextRenderer::~TextRenderer()
	{
		if (vao_ != 0) glDeleteVertexArrays(1, &vao_);
		if (vbo_ != 0) glDeleteBuffers(1, &vbo_);
	}

	void TextRenderer::Init()
	{
		// 1. Create and bind VAO
		glCreateVertexArrays(1, &vao_);
		glCreateBuffers(1, &vbo_);

		// 2. Pre-allocate VBO memory (e.g., space for 1000 characters)
		// 1 char = 6 vertices (2 triangles)
		size_t reservedSize = sizeof(TextVertex) * 6 * 1000;
		glNamedBufferData(vbo_, reservedSize, nullptr, GL_DYNAMIC_DRAW);

		// 3. Bind VBO to vertex binding slot 0
		glVertexArrayVertexBuffer(vao_, 0, vbo_, 0, sizeof(TextVertex));

		// Position (vec3)
		glEnableVertexArrayAttrib(vao_, 0);
		glVertexArrayAttribBinding(vao_, 0, 0);
		glVertexArrayAttribFormat(vao_, 0, 3, GL_FLOAT, GL_FALSE, offsetof(TextVertex, position));
	
		// UV (vec2)
		glEnableVertexArrayAttrib(vao_, 1);
		glVertexArrayAttribBinding(vao_, 1, 0);
		glVertexArrayAttribFormat(vao_, 1, 2, GL_FLOAT, GL_FALSE, offsetof(TextVertex, uv));

		// Color (vec4)
		glEnableVertexArrayAttrib(vao_, 2);
		glVertexArrayAttribBinding(vao_, 2, 0);
		glVertexArrayAttribFormat(vao_, 2, 4, GL_FLOAT, GL_FALSE, offsetof(TextVertex, color));

		//glBindVertexArray(0);
		
		// TMT_INFO << "TextRenderer initialized with reserved capacity: 1000 chars.";
	}

	void TextRenderer::DrawString(GLStateCache& glState, const std::u32string& text, float x, float y, float size, const glm::vec4& color, Font* font, const glm::mat4& model)
	{
		// @NOTE :
		// Pixel perfect handling is not implemented yet.
		// May cause minor visual issues (e.g. blurriness or jitter).
		
		std::u32string::const_iterator c;

		for (c = text.begin(); c != text.end(); c++)
		{
			const Glyph& glyph = font->GetGlyph(*c);

			// If the atlas changes, draw the current batch and clear it (Flush).
			if (currentAtlasIndex_ != -1 && currentAtlasIndex_ != glyph.atlasIndex)
				Flush(glState);

			currentAtlasIndex_ = glyph.atlasIndex;

			float xpos = x + glyph.bearing.x * size;
			float ypos = y - (glyph.size.y - glyph.bearing.y) * size;
			float w = glyph.size.x * size;
			float h = glyph.size.y * size;

			float u1 = glyph.uvMin.x;
			float v1 = glyph.uvMin.y;
			float u2 = glyph.uvMax.x;
			float v2 = glyph.uvMax.y;

			// Generate 6 vertices for two triangles (TL, BL, BR, TL, BR, TR) to form a quad.
			AddQuad(x, y, size, glyph, color, model);

			// Advance the cursor position for the next character.
			x += glyph.advance * size;
		}
	}

	void TextRenderer::Flush(GLStateCache& glState)
	{
		if (vertices_.empty()) return;

		auto& atlasManager = AtlasManager::GetInstance();
		atlasManager.BindAtlas(currentAtlasIndex_);
		glState.BindTexture(atlasManager.GetAtlas(currentAtlasIndex_)->GetHandle());

		glNamedBufferSubData(vbo_, 0, vertices_.size() * sizeof(TextVertex), vertices_.data());

		glState.BindVertexArray(vao_);
		//glBindVertexArray(vao_);
		glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(vertices_.size()));

		vertices_.clear();
	}

	void TextRenderer::AddQuad(float x, float y, float size, const Glyph& glyph, const glm::vec4& color, const glm::mat4 model)
	{
		float xpos = x + glyph.bearing.x * size;
		float ypos = y - (glyph.size.y - glyph.bearing.y) * size;
		float w = glyph.size.x * size;
		float h = glyph.size.y * size;

		float u1 = glyph.uvMin.x;
		float v1 = glyph.uvMin.y;
		float u2 = glyph.uvMax.x;
		float v2 = glyph.uvMax.y;

		vertices_.emplace_back(TextVertex{ model * glm::vec4(xpos, ypos + h, 0.0, 1.0),		{u1, v1}, color });
		vertices_.emplace_back(TextVertex{ model * glm::vec4(xpos, ypos, 0.0, 1.0),			{u1, v2}, color });
		vertices_.emplace_back(TextVertex{ model * glm::vec4(xpos + w, ypos, 0.0, 1.0),		{u2, v2}, color });

		vertices_.emplace_back(TextVertex{ model * glm::vec4(xpos, ypos + h, 0.0, 1.0),		{u1, v1}, color });
		vertices_.emplace_back(TextVertex{ model * glm::vec4(xpos + w, ypos, 0.0, 1.0),		{u2, v2}, color });
		vertices_.emplace_back(TextVertex{ model * glm::vec4(xpos + w, ypos + h, 0.0, 1.0),	{u2, v1}, color });
	}
}