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
// Created by gaeqs on 20/10/23.
//

#ifndef VISIMPL_CAMERAPOSITION_H
#define VISIMPL_CAMERAPOSITION_H

#include <rush/rush.h>
#include <engine/Engine.h>

namespace visimpl
{

  class CameraControllerComponent;

  struct CameraPosition
  {

    rush::Vec3f position;
    rush::Vec2f rotation;
    float radius;

    explicit CameraPosition(
      const neon::IdentifiableWrapper< CameraControllerComponent >& camera );

    explicit CameraPosition( const std::string& data );

    void apply(
      const neon::IdentifiableWrapper< CameraControllerComponent >& camera ) const;

    std::string toString( ) const;

  };

}


#endif //VISIMPL_CAMERAPOSITION_H
