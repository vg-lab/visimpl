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
// Created by gaelr on 5/07/23.
//

#ifndef VISIMPL_PLAYERCOMPONENT_H
#define VISIMPL_PLAYERCOMPONENT_H

#include <QObject>

#include <engine/Engine.h>
#include <simil/SpikesPlayer.h>

namespace visimpl
{

  class ParticleDomainManager;

  class PlayerComponentSignals : public QObject
  {
  Q_OBJECT

  public:
    PlayerComponentSignals( ) = default;

  signals:

    void onPlayerUpdated( float percentage ) const;

  };

  class PlayerComponent : public neon::Component
  {

    simil::SpikesPlayer* _player;
    ParticleDomainManager* _domainManager;
    float _updateDelay;

    float _elapsedTimeAfterUpdate;

    PlayerComponentSignals _signals;

    std::shared_ptr<neon::Task<void>> _uploadTask;

    void sendUpdate( bool killParticles );

  public:

    explicit PlayerComponent( );

    const PlayerComponentSignals& getSignals( ) const;

    void init( simil::SpikesPlayer* player ,
               ParticleDomainManager* domainManager );

    void onUpdate( float deltaTime ) override;

    bool isPlaying( ) const;

    bool isLooping( ) const;

    void setPlaying( bool playing );

    float getUpdateDelay( ) const;

    void setUpdateDelay( float updateDelay );

    float getElapsedTimeAfterUpdate( ) const;

    void nextStep( );

    void previousStep( );

    void stop( );

    void loop( bool loop );

    void playAt( float time );

    void restart( );

    void forceUpdate( );

  };

  REGISTER_COMPONENT( PlayerComponent , "Player" );

}

#endif //VISIMPL_PLAYERCOMPONENT_H
