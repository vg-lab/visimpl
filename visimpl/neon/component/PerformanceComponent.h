//
// Copyright (c) 2015-2023 VG-Lab/URJC.
//
// Authors: Gael Rial Costas <gael.rial.costas@urjc.es>
//
// This file is part of ViSimpl <https://github.com/vg-lab/visimpl>
//
// This library is free software; you can redistribute it and/or modify it under
// the terms of the GNU Lesser General Public License version 3.0 as published
// by the Free Software Foundation.
//
// This library is distributed in the hope that it will be useful, but WITHOUT
// ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
// FOR A PARTICULAR PURPOSE.  See the GNU Lesser General Public License for more
// details.
//
// You should have received a copy of the GNU Lesser General Public License
// along with this library; if not, write to the Free Software Foundation, Inc.,
// 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.

//
// Created by gaelr on 10/07/23.
//

#ifndef VISIMPL_PERFORMANCECOMPONENT_H
#define VISIMPL_PERFORMANCECOMPONENT_H

#include <engine/Engine.h>

class PerformanceComponent : public neon::Component
{

  std::vector< float > _delays = { };

  template< typename It >
  static float average( It begin , It end )
  {
    float average = 0.0f;
    float i = 0;
    for ( auto it = begin; it != end; ++it )
    {
      average += *it;
      i += 1.0f;
    }
    average /= i;
    return average;
  }

public:

  void onUpdate( float deltaTime ) override;

  void onKey(const neon::KeyboardEvent &event) override;

};


#endif //VISIMPL_PERFORMANCECOMPONENT_H
