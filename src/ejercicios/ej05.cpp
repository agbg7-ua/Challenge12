//========================================================================================
// Ejercicio 5: de una línea a un perfil, con el nombre al final
//
// TIENES QUE COMPLETAR: las líneas que faltan en parse_profile.
// Cada ❂❂ Your code ❂❂ es UNA línea, y su comentario dice lo que hace.
//
// 1. Pasa aquí tu código del papel, tal cual.
// 2. Ejecuta `make ej05`: las pruebas P1 y P2.
// 3. Si algo falla, corrígelo y explica cada cambio con su comentario:
//    `// FIX <tipo><nº>: <motivo>` (N, E, S o F, como dice la rúbrica).
// 4. Juega con tu versión: `make run CON=ej05`.
//========================================================================================
#include <ai/profile.hpp>
#include <scn/rules.hpp>

using enum ParseProblem;

std::expected<Profile, ParseProblem>
parse_profile(std::string_view line) {
   constexpr std::size_t FIELDS{ 4 + N_OPTIONS };
   Fields const f{ split_fields(line) };
   if (f.count < FIELDS) { return std::unexpected{ TooFewFields }; }
   if (f.count > FIELDS) { return std::unexpected { TooManyFields}; }

   Profile p{};
   auto walk{ number<float>(f.of[1], 0.5f, 4.0f) };
   if (!walk) { return std::unexpected{ walk.error() }; }
   p.walk = * walk;

   auto think{ number<std::int32_t>(f.of[2], 1, MAX_THINK) };
   if (!think) { return std::unexpected { think.error() }; }
   p.think_every = *think;

   auto react{ number<std::int32_t>(f.of[3], 0, 60) };
   if (!react) { return std::unexpected{ react.error() }; }
   p.react = *react;

   for (std::size_t k{}; k < N_OPTIONS; k += 1) {
      auto weight{ number<std::int32_t>(f.of[4 + k], 0, 300) };
      if (!weight) { return std::unexpected{ weight.error() }; } 
      p.weight[k] = *weight; // FIX E1 he puesto *weight[k] en vez de *weight, ppero eso no tiene sentido porque *weight[k] no existe, lo que quiero es asignar el valor de weight a p.weight[k] 
   }
   if (!p.name.assign(f.of[0])) { return std::unexpected { NameTooLong }; } // FIX F2 me ha faltado cerrar el parentesis del if
   return p;
}
