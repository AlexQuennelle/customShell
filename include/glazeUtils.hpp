#pragma once

#include <glaze/glaze.hpp>

template <typename... Ts> struct Overload : Ts...
{
	using Ts::operator()...;
};
template <class... Ts> Overload(Ts...) -> Overload<Ts...>;

struct glzOpts : glz::opts
{
	bool reflect_enums = true;
	bool skip_null_members = false;
};
