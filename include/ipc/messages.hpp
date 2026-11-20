#pragma once

#include "glazeUtils.hpp"

#include <glaze/glaze.hpp>

namespace IPC
{

struct Request;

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

template <> struct meta<IPC::Response>
{
	static constexpr auto value = &IPC::Response::data;
};

} //namespace glz
