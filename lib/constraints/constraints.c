/* constraints.c --- MicroBenchmark library. */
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

#include "internal/constraints.h"
#include "internal/utility/log.h"
#include "internal/utility/intl.h"
#include "internal/utility/xalloc.h"

#include <assert.h>
#include <stddef.h>
#include <string.h>

#define MICRO_BENCHMARK_SUBMODULE "common"
#define MICRO_BENCHMARK_MODULE "constraints:" MICRO_BENCHMARK_SUBMODULE

void
mbconstraints_init_ (mbconstraints_ *ptr)
{
  MB_TRACE ("Init %p\n", ptr);
  assert (ptr);
  memset (ptr, 0, sizeof (mbconstraints_));
}

void
mbconstraints_cleanup_ (mbconstraints_ *ptr)
{
  MB_TRACE ("Cleanup %p\n", ptr);
  assert (ptr);
  if (ptr->size.has_size)
    {
      for (size_t i = 0; i < ptr->size.num_dimensions; ++i)
        xfree_n (ptr->size.dimensions[i].sizes, sizeof (size_t),
                 ptr->size.dimensions[i].num_sizes);

      xfree_n (ptr->size.dimensions, sizeof (mbconstraints_size_dimension_),
               ptr->size.num_dimensions);
    }

  if (ptr->meter.has_custom_meters)
    xfree_n (ptr->meter.custom_meters, sizeof (micro_benchmark_custom_meter),
             ptr->meter.num_custom_meters);
}
