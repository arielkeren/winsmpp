#pragma once

#include <cstddef>
#include <vector>

class Request {
   public:
    virtual ~Request() = default;

    virtual std::vector<std::byte> serialize() const = 0;
};
