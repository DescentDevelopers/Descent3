/*
 * Descent 3
 * Copyright (C) 2026 Descent Developers
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <vector>

#include "3d.h"
#include "HardwareInternal.h"

namespace {
struct RecordingShader {
  std::vector<PosColorUV2Vertex> uploaded;

  template <typename Iter> std::size_t addVertexData(Iter begin, Iter end) {
    const auto offset = uploaded.size();
    uploaded.insert(uploaded.end(), begin, end);
    return offset;
  }
};
} // namespace

TEST(VertexUpload, SingleUVTriangleAndQuadUseSevenSlots) {
  RecordingShader shader;
  std::array<PosColorUVVertex, 4> vertices{};

  EXPECT_EQ(UploadSingleUVVertices(shader, vertices.begin(), vertices.begin() + 3), 0u);
  EXPECT_EQ(shader.uploaded.size(), 3u);
  EXPECT_EQ(UploadSingleUVVertices(shader, vertices.begin(), vertices.end()), 3u);
  EXPECT_EQ(shader.uploaded.size(), 7u);
}

TEST(VertexUpload, SingleUVPreservesAttributesAndClearsSecondUV) {
  RecordingShader shader;
  const std::array<PosColorUVVertex, 3> vertices{{
      {{1, 2, 3}, {0.1f, 0.2f, 0.3f, 0.4f}, {4, 5, 6, 7}},
      {{8, 9, 10}, {0.5f, 0.6f, 0.7f, 0.8f}, {11, 12, 13, 14}},
      {{15, 16, 17}, {0.9f, 1.0f, 0.25f, 0.75f}, {18, 19, 20, 21}},
  }};

  UploadSingleUVVertices(shader, vertices.begin(), vertices.end());
  ASSERT_EQ(shader.uploaded.size(), vertices.size());
  for (std::size_t i = 0; i < vertices.size(); ++i) {
    SCOPED_TRACE(i);
    const auto &src = vertices[i];
    const auto &dst = shader.uploaded[i];
    EXPECT_EQ(dst.pos, src.pos);
    EXPECT_EQ(dst.color.r, src.color.r);
    EXPECT_EQ(dst.color.g, src.color.g);
    EXPECT_EQ(dst.color.b, src.color.b);
    EXPECT_EQ(dst.color.a, src.color.a);
    EXPECT_EQ(dst.uv0.s, src.uv.s);
    EXPECT_EQ(dst.uv0.t, src.uv.t);
    EXPECT_EQ(dst.uv0.r, src.uv.r);
    EXPECT_EQ(dst.uv0.w, src.uv.w);
    EXPECT_EQ(dst.uv1.s, 0.0f);
    EXPECT_EQ(dst.uv1.t, 0.0f);
    EXPECT_EQ(dst.uv1.r, 0.0f);
    EXPECT_EQ(dst.uv1.w, 0.0f);
  }
}
