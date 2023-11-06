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
// Created by gaelr on 14/06/23.
//

#ifndef VISIMPL_GLOBALUPDATERCOMPONENT_H
#define VISIMPL_GLOBALUPDATERCOMPONENT_H

#include <engine/Engine.h>

namespace visimpl
{

  class PlayerComponent;

  class ViSimplModel;

  class GlobalUpdaterComponent : public neon::Component
  {

    float _time;
    float _decay;
    bool _solidMode;
    bool _accumulativeMode;

    const ViSimplModel& _viSimpl;
    neon::IdentifiableWrapper< PlayerComponent > _player;

  public:

    struct GlobalData
    {
      rush::Mat4f view;
      rush::Mat4f projection;
      rush::Mat4f viewProjection;
      rush::Vec4f leftPlane;
      rush::Vec4f rightPlane;
      float time;
      float decay;
      int solidMode;
      int accumulativeMode;
      int planesEnabled;
      int showPlanes;
    };

    explicit GlobalUpdaterComponent(
      const ViSimplModel& viSimpl ,
      neon::IdentifiableWrapper< PlayerComponent > player );

    void onPreDraw( ) override;

    float getTime( ) const;

    void setTime( float time );

    float getDecay( ) const;

    void setDecay( float decay );

    bool isSolidMode( ) const;

    void setSolidMode( bool solidMode );

    bool isAccumulativeMode( ) const;

    void setAccumulativeMode( bool accumulativeMode );

  };

  REGISTER_COMPONENT( GlobalUpdaterComponent , "Global Updater" )

}


#endif //VISIMPL_GLOBALUPDATERCOMPONENT_H
