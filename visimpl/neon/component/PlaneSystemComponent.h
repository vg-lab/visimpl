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
// Created by gaeqs on 31/10/23.
//

#ifndef VISIMPL_PLANESYSTEMCOMPONENT_H
#define VISIMPL_PLANESYSTEMCOMPONENT_H

#include <engine/Engine.h>

namespace visimpl
{

  class ViSimplModel;

  class PlaneSystemComponent : public neon::Component
  {

    const ViSimplModel& _viSimpl;

    std::shared_ptr< neon::Model > _model;

    uint32_t* _left;
    uint32_t* _right;

    size_t _dirtyCounter = 0;

  public:

    PlaneSystemComponent( const ViSimplModel& viSimpl ,
                          const std::shared_ptr< neon::Model >& model );

    ~PlaneSystemComponent( ) override;

    void onStart( ) override;

    void onPreDraw( ) override;

  };

}


#endif //VISIMPL_PLANESYSTEMCOMPONENT_H
