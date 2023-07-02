/* sizes.c --- MicroBenchmark library. */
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

#include "internal/constraints/size-fun.h"
#include "internal/utility/log.h"
#include "internal/utility/intl.h"
#include "internal/utility/xalloc.h"

#include <assert.h>
#include <stddef.h>
#include <string.h>

#define MICRO_BENCHMARK_SUBMODULE "sizes"
#define MICRO_BENCHMARK_MODULE "constraints:" MICRO_BENCHMARK_SUBMODULE

static const size_t size_dim = sizeof (mbconstraints_size_dimension_);

static void
copy_dimension (mbconstraints_size_dimension_ *lvalue, size_t num_sizes,
                const size_t *sizes)
{
  assert (lvalue);
  assert (sizes);
  lvalue->sizes = xmalloc_n (sizeof (size_t), num_sizes);
  lvalue->num_sizes = num_sizes;
  memcpy (lvalue->sizes, sizes, sizeof (size_t) * num_sizes);
}

void
mbconstraints_add_dimension_ (mbconstraints_ *tc, size_t num_sizes,
                              const size_t *sizes)
{
  assert (tc);
  const size_t dim = tc->size.num_dimensions++;
  if (tc->size.has_size)
    tc->size.dimensions = xrealloc_n (tc->size.dimensions, size_dim,
                                      tc->size.num_dimensions);
  else
    {
      tc->size.has_size = true;
      tc->size.dimensions = xmalloc_n (size_dim, tc->size.num_dimensions);
    }
  copy_dimension (&tc->size.dimensions[dim], num_sizes, sizes);
}

size_t
mbconstraints_dimensions_ (const mbconstraints_ *tc)
{
  assert (tc);
  return tc->size.num_dimensions;
}

void
mbconstraints_get_dimension_ (const mbconstraints_ *tc, size_t dimension,
                              size_t *n_sizes, const size_t **sizes)
{
  assert (tc);
  assert (n_sizes);
  assert (sizes);
  assert (dimension < tc->size.num_dimensions);
  *n_sizes = tc->size.dimensions[dimension].num_sizes;
  *sizes = tc->size.dimensions[dimension].sizes;
}
