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
// Created by gaelr on 21/06/23.
//

#include "ParticleDomainManager.h"

#include <visimpl/neon/NeonUtils.h>

namespace
{
  constexpr float SOLID_MODE_BINDING = 0;
}

namespace visimpl
{
  ParticleDomainManager::ParticleDomainManager(
    neon::Room* room ,
    std::shared_ptr < neon::Material > material ,
    GlobalUpdater globalUpdater )
    : _room( room )
      , _globalUpdater( globalUpdater )
      , _mode( VisualMode::Selection )
      , _material( material )
      , _gameObject( _room->newGameObject( ) )
      , _selectionCluster(
        _gameObject->newComponent < ParticleClusterComponent >(
          _room->getApplication( ) , material ) )
      , _groupClusters( )
      , _attributeClusters( )
      , _attributeNames( )
      , _attributeTypeGids( )
      , _accumulativeMode( false )
      , _solidMode( false )
  {
    TColorVec colors;
    colors.emplace_back( 0.0f , glm::vec4( 0.0f , 1.0f , 0.0f , 0.2f ) );
    colors.emplace_back( 0.35f , glm::vec4( 1.0f , 0.0f , 0.0f , 0.5f ) );
    colors.emplace_back( 0.7f , glm::vec4( 1.0f , 1.0f , 0.0f , 0.5f ) );
    colors.emplace_back( 1.0f , glm::vec4( 0.0f , 0.0f , 1.0f , 0.5f ) );
    _selectionCluster->setGradient( colors );
  }

  neon::Room* ParticleDomainManager::getRoom( ) const
  {
    return _room;
  }

  VisualMode ParticleDomainManager::getMode( ) const
  {
    return _mode;
  }

  void ParticleDomainManager::setMode( VisualMode mode )
  {
    _mode = mode;
    _selectionCluster->setActive( mode == VisualMode::Selection );
    for ( const auto& item : _groupClusters )
      item.second->setActive( mode == VisualMode::Groups );
    for ( const auto& item : _attributeClusters )
      item.second->setActive( mode == VisualMode::Attribute );
  }

  const ParticleDomainManager::Cluster&
  ParticleDomainManager::getSelectionCluster( ) const
  {
    return _selectionCluster;
  }

  void ParticleDomainManager::setSelection( const TGIDSet& gids ,
                                            const tGidPosMap& positions )
  {
    GIDUSet set( gids.begin( ) , gids.end( ) );
    _selectionCluster->setParticleData( set , positions );
  }

  void ParticleDomainManager::setSelection( const GIDUSet& gids ,
                                            const tGidPosMap& positions )
  {
    _selectionCluster->setParticleData( gids , positions );
  }

  size_t ParticleDomainManager::getAmountOfGroups( )
  {
    return _groupClusters.size( );
  }

  const std::map < std::string , ParticleDomainManager::Cluster >&
  ParticleDomainManager::getGroups( ) const
  {
    return _groupClusters;
  }

  ParticleDomainManager::Cluster
  ParticleDomainManager::getGroup( std::string name ) const
  {
    return _groupClusters.at( name );
  }

  ParticleDomainManager::Cluster
  ParticleDomainManager::createGroup( const GIDUSet& gids ,
                                      const tGidPosMap& positions ,
                                      const std::string& name )
  {
    auto old = _groupClusters.find( name );
    if ( old != _groupClusters.end( ) )
    {
      old->second->setParticleData( gids , positions );
      return old->second;
    }

    auto cluster = _gameObject->newComponent < ParticleClusterComponent >(
      _room->getApplication( ) , _material );
    cluster->setParticleData( gids , positions );
    cluster->setActive( _mode == VisualMode::Groups );
    _groupClusters.insert( std::make_pair( name , cluster ) );
    return cluster;
  }

  ParticleDomainManager::Cluster
  ParticleDomainManager::createGroupFromSelection( const tGidPosMap& positions ,
                                                   const std::string& name )
  {
    return createGroup( _selectionCluster->getNeuronIds( ) , positions , name );
  }

  void ParticleDomainManager::removeGroup( const std::string& name )
  {
    auto group = _groupClusters.find( name );
    if ( group != _groupClusters.end( ) )
    {
      group->second->destroyLater( );
      _groupClusters.erase( group );
    };
  }

  void ParticleDomainManager::clearGroups( )
  {
    for ( const auto& item : _groupClusters )
    {
      item.second->destroy( );
    }
    _groupClusters.clear( );
  }

  void ParticleDomainManager::selectAttribute(
    const std::vector < QColor >& colors ,
    const tGidPosMap& positions ,
    tNeuronAttributes attribute )
  {
    _attributeClusters.clear( );

    auto& names = _attributeNames[ attribute ];
    auto& typeGids = _attributeTypeGids[ attribute ];

    uint32_t i = 0;
    for ( const auto& name : names )
    {
      auto& gids = typeGids[ i ];
      GIDUSet set( gids.begin( ) , gids.end( ) );

      auto cluster = _gameObject->newComponent < ParticleClusterComponent >(
        _room->getApplication( ) , _material );
      cluster->setParticleData( set , positions );
      cluster->setActive( _mode == VisualMode::Attribute );
      _groupClusters.insert( std::make_pair( name , cluster ) );

      const auto currentIndex = i % colors.size( );
      const auto color = colors[ currentIndex ].toRgb( );
      const auto variations = generateColorPair( color );

      auto toGLM = [ ] ( const QColor& c )
      {
        return glm::vec4( c.redF( ) , c.greenF( ) , c.blueF( ) , c.alphaF( ) );
      };

      TColorVec colorVariation;
      colorVariation.emplace_back( 0.0f , toGLM( variations.first ) );
      colorVariation.emplace_back( 1.0f , toGLM( variations.second ) );
      cluster->setGradient( colorVariation );
      _attributeClusters[ name ] = cluster;
      i++;
    }
  }

  void ParticleDomainManager::clearAttributes( )
  {
    for ( const auto& item : _attributeClusters )
    {
      item.second->destroy( );
    }
    _attributeClusters.clear( );
    _attributeTypeGids.clear( );
    _attributeNames.clear( );
  }

  const tBoundingBox& ParticleDomainManager::getBoundingBox( ) const
  {
    return _selectionCluster->getBoundingBox( );
  }

  float ParticleDomainManager::getTime( ) const
  {
    return _globalUpdater->getTime( );
  }

  void ParticleDomainManager::setTime( float time )
  {
    _globalUpdater->setTime( time );
  }

  void ParticleDomainManager::addTime( float time , float endTime )
  {
    setTime( std::fmod( getTime( ) + time , endTime ) );
  }

  float ParticleDomainManager::getDecay( ) const
  {
    return _globalUpdater->getDecay( );
  }

  void ParticleDomainManager::setDecay( float decay )
  {
    _globalUpdater->setDecay( decay );
  }

#ifdef SIMIL_USE_BRION

  void ParticleDomainManager::initAttributeData(
    const TGIDSet& gids ,
    const brion::BlueConfig* blueConfig )
  {
    if ( blueConfig == nullptr ) return;
    brion::Circuit circuit( blueConfig->getCircuitSource( ) );
    uint32_t attributes = brion::NEURON_COLUMN_GID |
      brion::NEURON_MTYPE |
      brion::NEURON_ETYPE;
    const auto& attributeData = circuit.get( gids , attributes );

    auto rawMorphoNames = circuit.getTypes(
      brion::NEURONCLASS_MORPHOLOGY_CLASS );
    auto rawFuncNames = circuit.getTypes(
      brion::NEURONCLASS_FUNCTION_CLASS );

    _attributeNames[ T_TYPE_MORPHO ] = rawMorphoNames;
    _attributeNames[ T_TYPE_FUNCTION ] = rawFuncNames;
    auto& morphoNames = _attributeNames[ T_TYPE_MORPHO ];
    auto& funcNames = _attributeNames[ T_TYPE_FUNCTION ];
    std::sort( morphoNames.begin( ) , morphoNames.end( ) );
    std::sort( funcNames.begin( ) , funcNames.end( ) );

    morphoNames.erase(
      std::unique( morphoNames.begin( ) , morphoNames.end( ) ) ,
      morphoNames.end( ) );
    funcNames.erase( std::unique( funcNames.begin( ) , funcNames.end( ) ) ,
                     funcNames.end( ) );

    _attributeTypeGids[ T_TYPE_MORPHO ] =
      std::vector < std::vector < uint32_t > >( morphoNames.size( ) );
    _attributeTypeGids[ T_TYPE_FUNCTION ] =
      std::vector < std::vector < uint32_t > >( funcNames.size( ) );
    auto& morphoSets = _attributeTypeGids[ T_TYPE_MORPHO ];
    auto& funcSets = _attributeTypeGids[ T_TYPE_FUNCTION ];


    uint32_t i = 0;
    for ( const auto& gid : gids )
    {
      auto morphoType = boost::lexical_cast < unsigned int >(
        attributeData[ i ][ 1 ] );
      auto functionType = boost::lexical_cast < unsigned int >(
        attributeData[ i ][ 2 ] );

      auto& morphoName = rawMorphoNames[ morphoType ];
      auto& funcName = rawFuncNames[ functionType ];

      int morphoIndex = std::distance(
        morphoNames.begin( ) ,
        std::find( morphoNames.begin( ) , morphoNames.end( ) , morphoName ) );

      int funcIndex = std::distance(
        funcNames.begin( ) ,
        std::find( funcNames.begin( ) , funcNames.end( ) , funcName ) );


      morphoSets[ morphoIndex ].push_back( gid );
      funcSets[ funcIndex ].push_back( gid );

      i++;
    }
  }

#endif


  void ParticleDomainManager::processInput(
    const simil::SpikesCRange& spikes , bool killParticles )
  {
    switch ( _mode )
    {
    case VisualMode::Selection:
      processSelectionSpikes( spikes , killParticles );
      break;
    case VisualMode::Groups:
      processGroupSpikes( spikes , killParticles );
      break;
    case VisualMode::Attribute:
      processAttributeSpikes( spikes , killParticles );
      break;
    default:
      break;
    }
  }

  std::unordered_map < uint32_t , float >
  ParticleDomainManager::parseInput( const simil::SpikesCRange& spikes )
  {
    std::unordered_map < uint32_t , float > result;

    for ( simil::SpikesCIter spike = spikes.first ;
          spike != spikes.second ; ++spike )
    {
      if ( result.count( spike->second ) == 0 )
      {
        result[ spike->second ] = spike->first;
      }
    }
    return result;
  }

  void ParticleDomainManager::processSelectionSpikes(
    const simil::SpikesCRange& spikes ,
    bool killParticles )
  {
    auto holder = _room->getApplication( )->getCommandManager( ).
                         fetchCommandPool( );
    auto buffer = holder.getPool( ).beginCommandBuffer( true );

    _selectionCluster->processSpikes( parseInput( spikes ) , killParticles );
    _selectionCluster->getModel( )->flush( buffer );

    buffer->end( );
    buffer->submit( );
  }

  void ParticleDomainManager::processGroupSpikes(
    const simil::SpikesCRange& spikes ,
    bool killParticles )
  {
    auto holder = _room->getApplication( )->getCommandManager( ).
                         fetchCommandPool( );
    auto buffer = holder.getPool( ).beginCommandBuffer( true );

    auto input = parseInput( spikes );
    for ( const auto& item : _groupClusters )
    {
      item.second->processSpikes( input , killParticles );
      item.second->getModel( )->flush( buffer );
    }

    buffer->end( );
    buffer->submit( );
  }

  void ParticleDomainManager::processAttributeSpikes(
    const simil::SpikesCRange& spikes ,
    bool killParticles )
  {
    auto holder = _room->getApplication( )->getCommandManager( ).
                         fetchCommandPool( );
    auto buffer = holder.getPool( ).beginCommandBuffer( true );

    auto input = parseInput( spikes );
    for ( const auto& item : _attributeClusters )
    {
      item.second->processSpikes( input , killParticles );
      item.second->getModel( )->flush( buffer );
    }

    buffer->end( );
    buffer->submit( );
  }

  const std::map < std::string , ParticleDomainManager::Cluster >&
  ParticleDomainManager::getAttributeClusters( ) const
  {
    return _attributeClusters;
  }

  void
  ParticleDomainManager::updatePositions( const tGidPosMap& positions ) const
  {
    auto holder = _room->getApplication( )->getCommandManager( ).
                         fetchCommandPool( );
    auto buffer = holder.getPool( ).beginCommandBuffer( true );

    _selectionCluster->updatePositions( positions );
    _selectionCluster->getModel( )->flush( buffer );
    for ( const auto& item : _groupClusters )
    {
      item.second->updatePositions( positions );
      item.second->getModel( )->flush( buffer );
    }

    for ( const auto& item : _attributeClusters )
    {
      item.second->updatePositions( positions );
      item.second->getModel( )->flush( buffer );
    }

    buffer->end(  );
    buffer->submit(  );
  }

  GIDUSet ParticleDomainManager::getVisibleGIDS( ) const
  {
    switch ( _mode )
    {
    case VisualMode::Selection:
      return _selectionCluster->getNeuronIds( );
    case VisualMode::Groups:
      {
        GIDUSet set = { };
        for ( const auto& [ _ , cluster ] : _groupClusters )
        {
          const auto& c = cluster->getNeuronIds( );
          set.insert( c.cbegin( ) , c.cend( ) );
        }
        return set;
      }
    case VisualMode::Attribute:
      {
        GIDUSet set = { };
        for ( const auto& [ _ , cluster ] : _attributeClusters )
        {
          const auto& c = cluster->getNeuronIds( );
          set.insert( c.cbegin( ) , c.cend( ) );
        }
        return set;
      }
    case VisualMode::Undefined:
    default:
      return { };
    }
  }

  GIDUSet ParticleDomainManager::getGIDsInsidePlanes(
    const visimpl::PlaneSystem& planes ,
    const tGidPosMap& positions ) const
  {
    auto gids = getVisibleGIDS( );
    GIDUSet result;
    result.reserve( gids.size( ) );

    auto right = planes.getRightClippingPlane( );
    auto left = planes.getLeftClippingPlane( );

    for ( const auto& id : gids )
    {
      rush::Vec4f pos( positions.at( id ) , 1.0f );
      if ( right.dot( pos ) >= 0.0f && left.dot( pos ) >= 0.0f )
      {
        result.insert( id );
      }
    }

    return result;
  }
}
