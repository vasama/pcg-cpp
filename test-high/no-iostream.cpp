/*
 * PCG Random Number Generation for C++
 *
 * Copyright 2014-2022 Melissa O'Neill <oneill@pcg-random.org>,
 *                     and the PCG Project contributors.
 *
 * SPDX-License-Identifier: (Apache-2.0 OR MIT)
 *
 * Licensed under the Apache License, Version 2.0 (provided in
 * LICENSE-APACHE.txt and at http://www.apache.org/licenses/LICENSE-2.0)
 * or under the MIT license (provided in LICENSE-MIT.txt and at
 * http://opensource.org/licenses/MIT), at your option. This file may not
 * be copied, modified, or distributed except according to those terms.
 *
 * Distributed on an "AS IS" BASIS, WITHOUT WARRANTY OF ANY KIND, either
 * express or implied.  See your chosen license for details.
 *
 * For additional information about the PCG random number generation scheme,
 * visit http://www.pcg-random.org/.
 */

/*
 * Compile-only check that, unless PCG_ENABLE_IOSTREAM is defined, the
 * headers build without <iostream>, don't include it, and don't define
 * stream operators.
 */

#include "pcg_random.hpp"

// Include guards of libstdc++, libc++ and the MSVC STL respectively.
#if defined(_GLIBCXX_IOSTREAM) || defined(_LIBCPP_IOSTREAM) \
    || defined(_IOSTREAM_)
    #error "<iostream> was included without PCG_ENABLE_IOSTREAM"
#endif

// Instantiate some generators, now that iostreams can't hide missing includes.
uint64_t use_generators();
uint64_t use_generators()
{
    pcg32 a(42u, 54u);
    pcg64 b(42u, 54u);
    pcg32_k64 c(42u, 54u);
    a.advance(10u);
    b.discard(10u);
    c.advance(10u);
    return uint64_t(a()) ^ uint64_t(a(6u)) ^ uint64_t(b()) ^ uint64_t(c())
         ^ uint64_t(a == pcg32(42u, 54u));
}

// Bring in streams ourselves, to check that none of pcg's operators exist.
#include <sstream>
#include <type_traits>
#include <utility>

template <typename T, typename = void>
struct can_write : std::false_type {};

template <typename T>
struct can_write<T, decltype(void(std::declval<std::ostream&>()
                                  << std::declval<const T&>()))>
    : std::true_type {};

template <typename T, typename = void>
struct can_read : std::false_type {};

template <typename T>
struct can_read<T, decltype(void(std::declval<std::istream&>()
                                 >> std::declval<T&>()))>
    : std::true_type {};

static_assert(!can_write<pcg32>::value, "pcg32 has operator<<");
static_assert(!can_read<pcg32>::value,  "pcg32 has operator>>");
static_assert(!can_write<pcg64>::value, "pcg64 has operator<<");
static_assert(!can_read<pcg64>::value,  "pcg64 has operator>>");
static_assert(!can_write<pcg32_k64>::value, "pcg32_k64 has operator<<");
static_assert(!can_read<pcg32_k64>::value,  "pcg32_k64 has operator>>");
