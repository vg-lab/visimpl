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

#include <engine/Engine.h>

#include <visimpl/types.h>

namespace visimpl
{

  class ParticleClusterComponent : public neon::Component
  {

    std::unique_ptr< neon::Model > _model;

    std::unordered_map< uint32_t , uint32_t* > _neuronInstances;
    tBoundingBox _boundingBox;
    bool _active;

  public:

    explicit ParticleClusterComponent(
      neon::Application* application,
      std::shared_ptr< neon::Material > material );

    ~ParticleClusterComponent( ) override;

    void onStart() override;

    const tBoundingBox& getBoundingBox( ) const;

    bool isActive( ) const;

    void setActive( bool active );

    void setParticleData( const GIDUSet& gids , const tGidPosMap& positions );

  };

}


#endif //VISIMPL_PARTICLECLUSTERCOMPONENT_H
