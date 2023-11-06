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

#ifndef VISIMPL_PARTICLEDOMAINMANAGER_H
#define VISIMPL_PARTICLEDOMAINMANAGER_H

#include <vector>

#include <engine/Engine.h>

#include "component/ParticleClusterComponent.h"
#include "component/GlobalUpdaterComponent.h"

namespace visimpl
{

  class PlaneSystem;

  enum class VisualMode
  {
    Selection = 0 ,
    Groups = 1 ,
    Attribute = 2 ,
    Undefined
  };

  class ParticleDomainManager
  {

  public:
    using Cluster = neon::IdentifiableWrapper< ParticleClusterComponent >;
    using GlobalUpdater = neon::IdentifiableWrapper< GlobalUpdaterComponent >;

  private:

    neon::Room* _room;
    GlobalUpdater _globalUpdater;

    VisualMode _mode;

    std::shared_ptr< neon::Material > _material;
    neon::IdentifiableWrapper< neon::GameObject > _gameObject;

    Cluster _selectionCluster;
    std::map< std::string , Cluster > _groupClusters;
    std::map< std::string , Cluster > _attributeClusters;

    std::map< tNeuronAttributes , std::vector< std::string>> _attributeNames;
    std::map< tNeuronAttributes , std::vector< std::vector< uint32_t>> > _attributeTypeGids;

    bool _accumulativeMode , _solidMode;

  public:

    ParticleDomainManager(
      neon::Room* room ,
      std::shared_ptr< neon::Material > material ,
      GlobalUpdater globalUpdater );

    [[nodiscard]] neon::Room* getRoom( ) const;

    [[nodiscard]] VisualMode getMode( ) const;

    void setMode( VisualMode mode );

    const Cluster& getSelectionCluster( ) const;

    void setSelection( const TGIDSet& gids ,
                       const tGidPosMap& positions );

    void setSelection( const GIDUSet& gids ,
                       const tGidPosMap& positions );

    size_t getAmountOfGroups( );

    const std::map< std::string , Cluster >& getGroups( ) const;

    Cluster getGroup( std::string name ) const;

    Cluster createGroup( const GIDUSet& gids ,
                         const tGidPosMap& positions ,
                         const std::string& name );

    Cluster createGroupFromSelection( const tGidPosMap& positions ,
                                      const std::string& name );

    void removeGroup( const std::string& name );

    void clearGroups( );

    const std::map< std::string , Cluster >& getAttributeClusters( ) const;

    void selectAttribute(
      const std::vector< QColor >& colors ,
      const tGidPosMap& positions ,
      tNeuronAttributes attribute );

    void clearAttributes( );

    const tBoundingBox& getBoundingBox( ) const;

    float getTime( ) const;

    void setTime( float time );

    void addTime( float time , float endTime );

    float getDecay( ) const;

    void setDecay( float decay );

    GIDUSet getVisibleGIDS( ) const;

    GIDUSet getGIDsInsidePlanes( const PlaneSystem& planes ,
                                 const tGidPosMap& positions ) const;

#ifdef SIMIL_USE_BRION

    void initAttributeData( const TGIDSet& gids ,
                            const brion::BlueConfig* blueConfig );

#endif

    void updatePositions( const tGidPosMap& positions ) const;

    void processInput(
      const simil::SpikesCRange& spikes , bool killParticles );

  protected:

    std::unordered_map< uint32_t , float >
    parseInput( const simil::SpikesCRange& spikes );

    void processSelectionSpikes(
      const simil::SpikesCRange& spikes , bool killParticles );

    void processGroupSpikes(
      const simil::SpikesCRange& spikes , bool killParticles );

    void processAttributeSpikes(
      const simil::SpikesCRange& spikes , bool killParticles );

  };

}


#endif //VISIMPL_PARTICLEDOMAINMANAGER_H
