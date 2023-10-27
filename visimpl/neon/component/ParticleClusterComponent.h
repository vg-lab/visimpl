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

#ifndef VISIMPL_PARTICLECLUSTERCOMPONENT_H
#define VISIMPL_PARTICLECLUSTERCOMPONENT_H

#include <optional>

#include <engine/Engine.h>

#include <visimpl/types.h>

namespace visimpl
{

  struct ParticleClusterData
  {
    static constexpr size_t GRADIENT_SIZE = 256;
    glm::vec4 gradient[GRADIENT_SIZE];
    float sizes[GRADIENT_SIZE];
    float gradientDuration;
    float sizeDuration;
  };

  class ParticleClusterComponent : public neon::Component
  {

    std::unique_ptr< neon::Model > _model;

    GIDUSet _neuronIds;
    std::unordered_map< uint32_t , uint32_t* > _neuronInstances;
    tBoundingBox _boundingBox;
    bool _active;

    ParticleClusterData _clusterData;
    TColorVec _gradient;
    TSizeFunction _sizes;

  public:

    ParticleClusterComponent(
      neon::Application* application ,
      std::shared_ptr< neon::Material > material );

    ~ParticleClusterComponent( ) override;

    void onStart( ) override;

    neon::Model* getModel( ) const;

    const GIDUSet& getNeuronIds( ) const;

    const tBoundingBox& getBoundingBox( ) const;

    bool isActive( ) const;

    void setActive( bool active );

    void setParticleData( const GIDUSet& gids , const tGidPosMap& positions );

    void processSpikes( const std::unordered_map< uint32_t , float >& spikes ,
                        bool killAllParticles );

    void changeMaterial( std::shared_ptr< neon::Material > material );

    std::optional< uint32_t > getInstanceId( uint32_t neuronId ) const;

    const TColorVec& getGradient( ) const;

    TTransferFunction getGradientAsTransferFunction( ) const;

    const TSizeFunction& getParticleSize( ) const;

    void setGradient( const TColorVec& gradient );

    void setGradient( const TTransferFunction& gradient );

    void setParticleSize( const TSizeFunction& size );

    void updatePositions( const tGidPosMap& positions ) const;

  private:

    template< typename T >
    static T getGradientPoint(
      const std::vector< std::pair< float , T >>& gradient ,
      float t )
    {
      if ( gradient.empty( )) return T( );
      int size = static_cast<int>(gradient.size( ));
      int first = size - 1;
      for ( int i = 0; i < size; i++ )
      {
        if ( gradient[ i ].first > t )
        {
          first = i - 1;
          break;
        }
      }

      if ( first == -1 ) return gradient[ 0 ].second;
      if ( first == size - 1 ) return gradient[ first ].second;

      float start = gradient[ first ].first;
      float end = gradient[ first + 1 ].first;
      float normalizedT = ( t - start ) / ( end - start );

      return rush::mix( gradient[ first ].second ,
                        gradient[ first + 1 ].second ,
                        normalizedT );
    }

  };

  REGISTER_COMPONENT( ParticleClusterComponent , "Particle Cluster" );

}


#endif //VISIMPL_PARTICLECLUSTERCOMPONENT_H
