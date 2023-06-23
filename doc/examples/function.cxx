/*
 * Copyright © 2023 Miguel Ángel Arruga Vivas <rosen644835@gmail.com>
 *
 * This program is free software: you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation, either version 3 of the
 * License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see
 * <https://www.gnu.org/licenses/>.
 *
 * Additionally, permission is granted to copy, distribute and/or
 * modify this document under the terms of the GNU Free Documentation
 * License, Version 1.3 or any later version published by the Free
 * Software Foundation; with no Invariant Sections, no Front-Cover
 * Texts, and no Back-Cover Texts. A copy of the license is included
 * in the section entitled "GNU Free Documentation License".
 */
#include <mbenchmark/all.hpp>

#include <chrono>
#include <thread>

static void
do_something (std::vector<std::size_t> const&)
{
  // Here comes the code
  std::this_thread::sleep_for (std::chrono::seconds (1));
}

static auto rtest = micro_benchmark::register_test("auto", &do_something);

static void
directed_something (micro_benchmark::state& s, std::vector<std::size_t> const&)
{
  while (s.keep_running ())
    {
      // Here comes the code
      std::this_thread::sleep_for (std::chrono::seconds (1));
    }
}

static auto dtest = micro_benchmark::register_test("directed", &directed_something);

int
main (int argc, char* argv[])
{
  return micro_benchmark::main (argc, argv);
}
