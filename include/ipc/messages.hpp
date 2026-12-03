#pragma once

#include "glazeUtils.hpp"

#include <glaze/glaze.hpp>

namespace IPC
{

enum class LauncherPosition : uint8_t
{
	Button,
	Center,
};
struct RequestLauncher
{
	LauncherPosition position;
};
using RequestType = std::variant<RequestLauncher>;
struct Request
{
	RequestType request;
};

using ResponsePayload = std::variant<std::string>;
struct ResponseSuccess
{
	ResponsePayload success;
};
struct ResponseError
{
	std::string error;
};
struct Response
{
	std::variant<ResponseSuccess, ResponseError> data;
};

} //namespace IPC

namespace glz
{

template <> struct meta<IPC::RequestLauncher>
{
	static constexpr auto value = &IPC::RequestLauncher::position;
};
template <> struct meta<IPC::Response>
{
	static constexpr auto value = &IPC::Response::data;
};
#ifndef __clangd__
template <> struct meta<IPC::Request>
{
	using T = IPC::Request;
	static constexpr size_t varSize = std::variant_size_v<IPC::RequestType>;
	static constexpr auto dealiased = std::meta::dealias(^^IPC::RequestType);
	static constexpr auto types
		= std::define_static_array(std::meta::template_arguments_of(dealiased));

	static constexpr auto custom_read
		= [](IPC::Request& self, const generic& input, context& ctx) -> void
	{
		namespace rv = std::ranges::views;

		if (!input.is_object())
			return;

		ctx.error = error_code::no_matching_variant_type;
		ctx.custom_error_message = "Could not find Variant type";

		const auto& obj = input.get_object();
		const auto& var = obj.begin()->second;

		template for (constexpr auto I : rv::iota(0u, varSize))
		{
			constexpr auto V = types[I];

			std::string_view typeName = std::meta::identifier_of(V);
			// typeName.remove_suffix(5);
			if (obj.begin()->first == typeName)
			{
				using VarType = [:V:];
				VarType request;
				auto err = read<glzOpts{}>(request, var);
				if (err.ec != error_code::none)
				{
					ctx.error = err.ec;
					ctx.custom_error_message = err.custom_error_message;
				}
				else
				{
					ctx.error = error_code::none;
					ctx.custom_error_message = "";
					self.request = request;
				}
			}
		}
	};
	static constexpr auto custom_write
		= [](T& self) -> std::map<std::string_view, IPC::RequestType>
	{
		namespace rv = std::ranges::views;

		const size_t idx = self.request.index();

		std::string_view requestType;
		template for (constexpr auto I : rv::iota(0u, varSize))
		{
			constexpr auto V = types[I];
			if (idx == I)
			{
				std::string_view typeName = std::meta::identifier_of(V);
				// typeName.remove_suffix(5);
				requestType = typeName;
			}
		}
		return {{requestType, self.request}};
	};
	static constexpr auto value = glz::custom<custom_read, custom_write>;
};
#endif

} //namespace glz
