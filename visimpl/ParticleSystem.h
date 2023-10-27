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
// Created by gaeqs on 17/10/23.
//

#ifndef VISIMPL_PARTICLESYSTEM_H
#define VISIMPL_PARTICLESYSTEM_H

#include <map>
#include <rush/rush.h>

#include <simil/simil.h>

namespace visimpl
{

  class ParticleSystem
  {

    std::unordered_map< uint32_t , rush::Vec3f > _positions;
    std::pair< rush::Vec3f , rush::Vec3f > _boundingBox;

  public:

    ParticleSystem( );

    ParticleSystem( const std::vector< uint32_t >& ids ,
                    const std::vector< rush::Vec3f >& positions ,
                    const rush::Vec3f& scale );

    ParticleSystem( simil::SimulationPlayer* player ,
                    const rush::Vec3f& scale );


    const std::unordered_map< uint32_t , rush::Vec3f >& getPositions( ) const;

    const std::pair< rush::Vec3f , rush::Vec3f >& getBoundingBox( ) const;

  };

}


#endif //VISIMPL_PARTICLESYSTEM_H
