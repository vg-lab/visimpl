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
    , _neuronIds( )
    , _neuronInstances( )
    , _boundingBox( )
    , _active( true )
    , _clusterData( )
    , _gradient( )
    , _sizes( )
  {
    _gradient.emplace_back( 0.0f , rush::Vec4f( 1.0f , 0.0f , 0.0f , 1.0f ));
    _gradient.emplace_back( 1.0f , rush::Vec4f( 0.4f , 0.0f , 0.0f , 1.0f ));
    _sizes.emplace_back( 0.0f , 50.0f );
    _sizes.emplace_back( 1.0f , 15.0f );
    setGradient( _gradient );
    setParticleSize( _sizes );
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
    if ( _active )
    {
      getRoom( )->markUsingModel( _model.get( ));
    }
  }

  neon::Model* ParticleClusterComponent::getModel( ) const
  {
    return _model.get( );
  }

  const GIDUSet& ParticleClusterComponent::getNeuronIds( ) const
  {
    return _neuronIds;
  }

  const tBoundingBox& ParticleClusterComponent::getBoundingBox( ) const
  {
    return _boundingBox;
  }

  void ParticleClusterComponent::setParticleData( const GIDUSet& gids ,
                                                  const tGidPosMap& positions )
  {
    _neuronIds = gids;

    // Clear
    std::queue< uint32_t* > unusedIds;
    for ( const auto& [_ , id]: _neuronInstances )
    {
      unusedIds.emplace( id );
    }
    _neuronInstances.clear( );

    float inf = std::numeric_limits< float >::infinity( );

    rush::Vec3f min( inf , inf , inf );
    rush::Vec3f max = -min;

    for ( const uint32_t& id: gids )
    {
      uint32_t* instanceId;

      if ( !unusedIds.empty( ))
      {
        instanceId = unusedIds.front( );
        unusedIds.pop( );
      }
      else
      {
        auto result = _model->createInstance( );
        if ( !result.isOk( ))
        {
          std::cerr << result.getError( ) << std::endl;
          break;
        }
        instanceId = result.getResult( );
      }

      _neuronInstances.insert( std::make_pair( id , instanceId ));

      auto vec = positions.find( id );
      if ( vec != positions.end( ))
      {
        rush::Vec3f v = vec->second;
        _model->uploadData( *instanceId, 0 , ParticleInstancePosition{ v , inf } );
        _model->uploadData( *instanceId, 1 , ParticleInstanceTimestamp{ inf } );

        min = rush::min( min , v );
        max = rush::max( max , v );
      }
      else
      {
        std::cerr << "Couldn't find position for neuron " << id << std::endl;
      }
    }

    while ( !unusedIds.empty( ))
    {
      _model->freeInstance( *unusedIds.front( ));
      unusedIds.pop( );
    }

    _boundingBox = std::make_pair(
      glm::vec3( min.x( ) , min.y( ) , min.z( )) ,
      glm::vec3( max.x( ) , max.y( ) , max.z( ))
    );
  }

  void ParticleClusterComponent::processSpikes(
    const std::unordered_map< uint32_t , float >& spikes ,
    bool killAllParticles )
  {
    if ( killAllParticles )
    {
      float inf = -std::numeric_limits< float >::infinity( );
      for ( const auto& neuron: _neuronIds )
      {
        auto instance = _neuronInstances.find( neuron );
        if ( instance == _neuronInstances.end( )) continue;
        auto data = *_model->fetchData< ParticleInstanceTimestamp >(
          *instance->second, 1 );

        auto time = spikes.find( neuron );
        if ( time != spikes.end( ))
        {
          data.timestamp = time->second;
        }
        else
        {
          data.timestamp = inf;
        }

        _model->uploadData( *instance->second, 1 , data );
      }
    }
    else
    {
      for ( const auto& [neuron , time]: spikes )
      {
        auto instance = _neuronInstances.find( neuron );
        if ( instance == _neuronInstances.end( )) continue;
        auto data = *_model->fetchData< ParticleInstanceTimestamp >(
          *instance->second, 1 );

        data.timestamp = time;
        _model->uploadData( *instance->second, 1 , data );
      }
    }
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

  void ParticleClusterComponent::changeMaterial(
    std::shared_ptr< neon::Material > material )
  {
    for ( uint32_t i = 0; i < _model->getMeshesAmount( ); ++i )
    {
      auto& materials = _model->getMesh( i )->getMaterials( );
      materials.clear( );
      materials.insert( material );
    }
  }

  std::optional< uint32_t >
  ParticleClusterComponent::getInstanceId( uint32_t neuronId ) const
  {
    auto id = _neuronInstances.find( neuronId );
    if ( id == _neuronInstances.end( )) return { };
    return *id->second;
  }

  void
  ParticleClusterComponent::setGradient( const TTransferFunction& gradient )
  {
    visimpl::TColorVec gColors;
    for ( const auto& c: gradient )
    {
      gColors.emplace_back( c.first , colorQtToRush( c.second ));
    }

    setGradient( gColors );
  }

  void ParticleClusterComponent::setGradient( const TColorVec& gradient )
  {
    _gradient = gradient;
    if ( gradient.empty( ))
    {
      std::cerr << "Warning: empty gradient given at " << __FILE__ << std::endl;
      return;
    }

    float maxTime = gradient.back( ).first;
    for ( size_t i = 0; i < ParticleClusterData::GRADIENT_SIZE; ++i )
    {
      auto f = static_cast<float>(i);
      float time = f * maxTime / ( ParticleClusterData::GRADIENT_SIZE - 1.0f );
      _clusterData.gradient[ i ] = getGradientPoint( gradient , time );
    }

    _clusterData.gradientDuration = maxTime;

    _model->getUniformBuffer( )->uploadData( 0 , _clusterData );
  }

  void ParticleClusterComponent::setParticleSize( const TSizeFunction& size )
  {
    _sizes = size;
    if ( size.empty( ))
    {
      std::cerr << "Warning: empty size given at " << __FILE__ << std::endl;
      return;
    }

    float maxTime = size.back( ).first;
    for ( size_t i = 0; i < ParticleClusterData::GRADIENT_SIZE; ++i )
    {
      auto f = static_cast<float>(i);
      float time = f * maxTime / ( ParticleClusterData::GRADIENT_SIZE - 1.0f );
      _clusterData.sizes[ i ] = getGradientPoint( size , time );
    }

    _clusterData.sizeDuration = maxTime;
    _model->getUniformBuffer( )->uploadData( 0 , _clusterData );
  }

  const TColorVec& ParticleClusterComponent::getGradient( ) const
  {
    return _gradient;
  }

  const TSizeFunction& ParticleClusterComponent::getParticleSize( ) const
  {
    return _sizes;
  }

  TTransferFunction
  ParticleClusterComponent::getGradientAsTransferFunction( ) const
  {
    TTransferFunction gColors;
    for ( const auto& c: _gradient )
    {
      gColors.emplace_back( c.first , colorRushToQt( c.second ));
    }

    return gColors;
  }

  void ParticleClusterComponent::updatePositions(
    const visimpl::tGidPosMap& positions ) const
  {
    for ( const auto [id , neonId]: _neuronInstances )
    {
      auto data = *_model->fetchData< ParticleInstancePosition >( *neonId, 0 );
      data.position = positions.at( id );
      _model->uploadData( *neonId, 0 , data );
    }
  }

}
