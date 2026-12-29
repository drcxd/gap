#pragma once

enum class DrawMode {
  Points,
  LineStrip,
  LineLoop,
  Lines,
  Triangles,
  TriangleStrip,
  TriangleFan
};

class IndexBuffer;

void Draw(IndexBuffer const& index_buffer, DrawMode mode);
void Draw(int vertex_count, DrawMode mode);
void DrawInstanced(IndexBuffer const& index_buffer,
                   DrawMode mode,
                   int instance_count);
void DrawInstanced(int vertex_count,
                   DrawMode mode,
                   int instance_count);
