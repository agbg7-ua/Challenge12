//========================================================================================
// Ejercicio 1: una curva sin tramo
//
// TIENES QUE CONSTRUIR: curve_value, con las líneas del enunciado, como en tu papel.
//
// 1. Pasa aquí tu código del papel, tal cual.
// 2. Ejecuta `make ej01`: las pruebas P1 y P2.
// 3. Si algo falla, corrígelo y explica cada cambio con su comentario:
//    `// FIX <tipo><nº>: <motivo>` (N, E, S o F, como dice la rúbrica).
// 4. Juega con tu versión: `make run CON=ej01`.
//========================================================================================
#include <ai/utility.hpp>

std::int32_t
curve_value(Curve const& c, std::int32_t x) {
   // ❂❂ Your code ❂❂
   if (c.kind == CurveKind::Step) { return x < c.x0 ? c.y0 : c.y1; } // G
   if (c.x0 == c.x1) { return x < c.x0 ? c.y0 : c.y1; } // I
   std::int32_t const width{ c.x1 - c.x0 }; // C
   std::int32_t const run{ x - c.x0 }; // H
   if (c.kind == CurveKind::Quadratic) // L
   { // A
      return c.y0 + (c.y1 - c.y0) * run * run / (width * width); // N
   } // B
   if (x >= c.x1) { return c.y1; } // E
   if (x <= c.x0) { return c.y0; } // K
   return c.y0 + (c.y1 - c.y0) * run / width; // F
}
