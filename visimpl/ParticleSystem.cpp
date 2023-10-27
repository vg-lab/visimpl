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

#include "ParticleSystem.h"

namespace visimpl
{

  ParticleSystem::ParticleSystem( )
    : _positions( )
    , _boundingBox( )
  {

  }

  ParticleSystem::ParticleSystem( const std::vector< uint32_t >& ids ,
                                  const std::vector< rush::Vec3f >& positions ,
                                  const rush::Vec3f& scale )
    : _positions( )
    , _boundingBox( )
  {
    if ( positions.empty( )) return;

    if ( ids.size( ) < positions.size( ))
    {
      std::cerr << __FILE__ << ":" << __LINE__ << "| Not enough GIDs."
                << std::endl;
      return;
    }

    _boundingBox = { positions[ 0 ] * scale , positions[ 0 ] * scale };
    _positions.reserve( positions.size( ));
    auto it = ids.cbegin( );
    for ( const auto& p: positions )
    {
      auto position = p * scale;
      _positions.emplace( *it++ , position );
      _boundingBox.first = rush::min( _boundingBox.first , position );
      _boundingBox.second = rush::max( _boundingBox.second , position );
    }
  }

  ParticleSystem::ParticleSystem( simil::SimulationPlayer* player ,
                                  const rush::Vec3f& scale )
  {
    auto positions = player->positions( );
    if ( positions.empty( )) return;
    auto& ids = player->gids( );

    auto f = positions[ 0 ];
    auto firstPosition = rush::Vec3f( f.x( ) , f.y( ) , f.z( )) * scale;

    _boundingBox = { firstPosition , firstPosition };
    _positions.reserve( positions.size( ));
    auto it = ids.cbegin( );
    for ( const auto& p: positions )
    {
      auto position = rush::Vec3f( p.x( ) , p.y( ) , p.z( )) * scale;
      _positions.emplace( *it++ , position );
      _boundingBox.first = rush::min( _boundingBox.first , position );
      _boundingBox.second = rush::max( _boundingBox.second , position );
    }
  }

  const std::unordered_map< uint32_t , rush::Vec3f >&
  ParticleSystem::getPositions( ) const
  {
    return _positions;
  }

  const std::pair< rush::Vec3f , rush::Vec3f >&
  ParticleSystem::getBoundingBox( ) const
  {
    return _boundingBox;
  }

}
