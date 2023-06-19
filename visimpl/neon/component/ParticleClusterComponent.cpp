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
// Created by gaelr on 19/06/23.
//

#include "ParticleClusterComponent.h"

#include <visimpl/neon/NeonUtils.h>

namespace visimpl
{

  ParticleClusterComponent::ParticleClusterComponent(
    neon::Application* application ,
    std::shared_ptr< neon::Material > material )
    : _model( visimpl::createParticleModel( application , material ))
    , _neuronInstances( )
    , _boundingBox( )
    , _active( true )
  {
  }

  ParticleClusterComponent::~ParticleClusterComponent( )
  {
    if ( _active )
    {
      getRoom( )->unmarkUsingModel( _model.get( ));
    }
  }

  void ParticleClusterComponent::onStart( )
  {
    getRoom( )->markUsingModel( _model.get( ));
  }

  const tBoundingBox& ParticleClusterComponent::getBoundingBox( ) const
  {
    return _boundingBox;
  }

  void ParticleClusterComponent::setParticleData( const GIDUSet& gids ,
                                                  const tGidPosMap& positions )
  {
    float minLimit = std::numeric_limits< float >::min( );
    float maxLimit = std::numeric_limits< float >::max( );
    glm::vec3 min( maxLimit , maxLimit , maxLimit );
    glm::vec3 max( minLimit , minLimit , minLimit );

    for ( const uint32_t& id: gids )
    {
      auto result = _model->createInstance( );
      if ( !result.isOk( ))
      {
        std::cerr << result.getError( ) << std::endl;
        break;
      }

      _neuronInstances.insert( std::make_pair( id , result.getResult( )));

      auto vec = positions.find( id );
      if ( vec != positions.end( ))
      {
        glm::vec3 v{ vec->second.x , vec->second.y , vec->second.z };
        _model->uploadData( *result.getResult( ) , ParticleInstanceData{ v } );

        min = glm::min( min , v );
        max = glm::max( max , v );
      }
      else
      {
        std::cerr << "Couldn't find position for neuron " << id << std::endl;
      }
    }

    _boundingBox = std::make_pair( min , max );
  }

  bool ParticleClusterComponent::isActive( ) const
  {
    return _active;
  }

  void ParticleClusterComponent::setActive( bool active )
  {
    if ( _active == active ) return;
    _active = active;
    if ( active )
    {
      getRoom( )->markUsingModel( _model.get( ));
    }
    else
    {
      getRoom( )->unmarkUsingModel( _model.get( ));
    }
  }

}
