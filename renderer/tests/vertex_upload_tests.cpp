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
#include <iterator>

#include "3d.h"
#include "HardwareInternal.h"

namespace {
struct RecordingShader {
  std::size_t next_vertex = 0;

  template <typename Iter> std::size_t addVertexData(Iter begin, Iter end) {
    const auto offset = next_vertex;
    next_vertex += std::distance(begin, end);
    return offset;
  }
};
} // namespace

TEST(VertexUpload, SingleUVTriangleAndQuadUseSevenSlots) {
  RecordingShader shader;
  std::array<PosColorUVVertex, 4> vertices{};

  EXPECT_EQ(UploadSingleUVVertices(shader, vertices.begin(), vertices.begin() + 3), 0u);
  EXPECT_EQ(shader.next_vertex, 3u);
  EXPECT_EQ(UploadSingleUVVertices(shader, vertices.begin(), vertices.end()), 3u);
  EXPECT_EQ(shader.next_vertex, 7u);
}
