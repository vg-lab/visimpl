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
// Created by gaelr on 10/10/23.
//

#ifndef VISIMPL_NEONMODEL_H
#define VISIMPL_NEONMODEL_H

#include <engine/Engine.h>

#include <visimpl/neon/ParticleDomainManager.h>

namespace visimpl
{

  class GlobalUpdaterComponent;

  class PlayerComponent;

  class EventContainerComponent;

  class CameraControllerComponent;

  struct NeonModel
  {
    std::weak_ptr< neon::Room > room;
    std::weak_ptr< neon::FrameBuffer > screenFrameBuffer;

    std::unique_ptr< ParticleDomainManager > domainManager;

    neon::IdentifiableWrapper< CameraControllerComponent > camera;
    neon::IdentifiableWrapper< GlobalUpdaterComponent > globalUpdater;
    neon::IdentifiableWrapper< PlayerComponent > player;
    neon::IdentifiableWrapper< EventContainerComponent > eventContainer;

    rush::Vec4f getClearColor( ) const;

    void setClearColor( const rush::Vec4f& color );
  };

}


#endif //VISIMPL_NEONMODEL_H
