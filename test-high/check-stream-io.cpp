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
 * Checks that generators survive a round trip through a stream: writing one
 * out and reading it back into a fresh generator must give an equal
 * generator that produces the same output.
 */

#include <iostream>
#include <sstream>

#define PCG_ENABLE_IOSTREAM 1
#include "pcg_random.hpp"

template <typename RNG>
static bool round_trip()
{
    RNG original(42u);
    for (int i = 0; i < 1000; ++i)
        original();

    std::stringstream buffer;
    buffer << original;

    RNG copy;
    buffer >> copy;
    if (buffer.fail() || copy != original)
        return false;

    for (int i = 0; i < 1000; ++i)
        if (copy() != original())
            return false;

    return true;
}

static int failures = 0;

#define CHECK(RNG)                                                  \
    if (round_trip<RNG>()) {                                        \
        std::cout << #RNG ": ok\n";                                 \
    } else {                                                        \
        std::cout << #RNG ": FAILED\n";                             \
        ++failures;                                                 \
    }

int main()
{
    // Normal generators, including 8-bit and 128-bit state and output
    CHECK(pcg32)
    CHECK(pcg32_oneseq)
    CHECK(pcg32_fast)
    CHECK(pcg64)
    CHECK(pcg8_once_insecure)
    CHECK(pcg128_once_insecure)

    // Extended generators, both k-dimensionally equidistributed (k)
    // and not (c)
    CHECK(pcg32_k2)
    CHECK(pcg32_k64)
    CHECK(pcg32_k64_fast)
    CHECK(pcg32_c64)
    CHECK(pcg32_c64_oneseq)
    CHECK(pcg32_c1024_fast)

    return failures != 0;
}
