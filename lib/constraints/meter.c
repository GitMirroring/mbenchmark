/* meters.c --- MicroBenchmark library. */
/*
 * Copyright © 2023 Miguel Ángel Arruga Vivas <rosen644835@gmail.com>
 *
 * This file is part of MicroBenchmark.
 *
 * MicroBenchmark is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation; either version 3 of
 * the License, or (at your option) any later version.
 *
 * MicroBenchmark is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with MicroBenchmark.  If not, see
 * <http://www.gnu.org/licenses/>.
 */
#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include "internal/constraints/meter-fun.h"
#include "internal/utility/log.h"
#include "internal/utility/intl.h"
#include "internal/utility/xalloc.h"

#include <assert.h>
#include <stddef.h>
#include <string.h>

#define MICRO_BENCHMARK_SUBMODULE "meters"
#define MICRO_BENCHMARK_MODULE "constraints:" MICRO_BENCHMARK_SUBMODULE

bool
mbconstraints_has_calculator_ (const mbconstraints_ *tc)
{
  assert (tc);
  return tc->meter.has_custom_stats;
}

micro_benchmark_custom_time_calculator
mbconstraints_get_calculator_ (const mbconstraints_ *tc)
{
  assert (tc);
  assert (mbconstraints_has_calculator_ (tc));
  return tc->meter.custom_stats;
}

void
mbconstraints_set_calculator_ (mbconstraints_ *tc,
                               micro_benchmark_custom_time_calculator c)
{
  assert (tc);
  tc->meter.has_custom_stats = true;
  tc->meter.custom_stats = c;
}

void
mbconstraints_add_meter_ (mbconstraints_ *tc, micro_benchmark_custom_meter m)
{
  assert (tc);
  const size_t pos = tc->meter.num_custom_meters++;
  tc->meter.custom_meters =
    xrealloc_n (tc->meter.custom_meters,
                sizeof (micro_benchmark_custom_meter),
                tc->meter.num_custom_meters);
  tc->meter.has_custom_meters = true;
  tc->meter.custom_meters[pos] = m;
}

size_t
mbconstraints_num_meters_ (const mbconstraints_ *tc)
{
  assert (tc);
  return tc->meter.num_custom_meters;
}

micro_benchmark_custom_meter
mbconstraints_get_meter_ (const mbconstraints_ *tc, size_t pos)
{
  assert (tc);
  assert (pos < mbconstraints_num_meters_ (tc));
  return tc->meter.custom_meters[pos];
}

bool
mbconstraints_has_chrono_ (const mbconstraints_ *tc)
{
  assert (tc);
  return tc->meter.has_chronometer;
}

micro_benchmark_clock_type
mbconstraints_get_chrono_type_ (const mbconstraints_ *tc)
{
  assert (mbconstraints_has_chrono_ (tc));
  return tc->meter.chrono_type;
}

micro_benchmark_chronometer_provider
mbconstraints_get_chrono_provider_ (const mbconstraints_ *tc)
{
  assert (mbconstraints_has_chrono_ (tc));
  return tc->meter.chrono_provider;
}

micro_benchmark_meter
mbconstraints_get_chrono_tmpl_ (const mbconstraints_ *tc)
{
  assert (mbconstraints_has_chrono_ (tc));
  static const micro_benchmark_chronometer_provider up =
    MICRO_BENCHMARK_CHRONO_PROVIDER_USER_PROVIDED;
  assert (mbconstraints_get_chrono_provider_ (tc) == up);
  (void) up;
  return &tc->meter.chrono_tmpl;
}

void
mbconstraints_set_chrono_ (mbconstraints_ *tc,
                           micro_benchmark_clock_type type,
                           micro_benchmark_chronometer_provider p)
{
  assert (tc);
  assert (p != MICRO_BENCHMARK_CHRONO_PROVIDER_USER_PROVIDED);
  tc->meter.has_chronometer = true;
  tc->meter.chrono_type = type;
  tc->meter.chrono_provider = p;
}

void
mbconstraints_set_custom_chrono_ (mbconstraints_ *tc,
                                  micro_benchmark_clock_type type,
                                  micro_benchmark_meter m)
{
  assert (tc);
  assert (m);
  tc->meter.has_chronometer = true;
  tc->meter.chrono_type = type;
  tc->meter.chrono_provider = MICRO_BENCHMARK_CHRONO_PROVIDER_USER_PROVIDED;
  tc->meter.chrono_tmpl = *m;
}
