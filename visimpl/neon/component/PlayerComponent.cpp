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

#include "PlayerComponent.h"

#include <functional>
#include <visimpl/neon/ParticleDomainManager.h>

void visimpl::PlayerComponent::sendUpdate( bool killParticles )
{
  auto task = getApplication( )->getTaskRunner( ).executeAsync(
    [this, killParticles, task = _uploadTask]
    {
      if ( task != nullptr ) task->wait( );
      _domainManager->processInput( _player->spikesNow( ) , killParticles );
    }
  );

  _uploadTask = task;
  _domainManager->setTime( _player->currentTime( ) );

#ifdef VISIMPL_USE_ZEROEQ
  _player->sendCurrentTimestamp( );
#endif
  emit _signals.onPlayerUpdated( _player->GetRelativeTime( ) );
}

visimpl::PlayerComponent::PlayerComponent( )
  : _player( nullptr )
    , _domainManager( nullptr )
    , _updateDelay( 1.0f )
    , _elapsedTimeAfterUpdate( 0.0f )
    , _signals( )
{
}

void visimpl::PlayerComponent::init(
  simil::SpikesPlayer* player ,
  visimpl::ParticleDomainManager* domainManager )
{
  _player = player;
  _domainManager = domainManager;
  _elapsedTimeAfterUpdate = 0.0f;
}

void visimpl::PlayerComponent::onUpdate( float deltaTime )
{
  if ( !isPlaying( ) ) return;
  _elapsedTimeAfterUpdate += deltaTime;
  if ( _elapsedTimeAfterUpdate < _updateDelay ) return;
  _elapsedTimeAfterUpdate = 0.0f;
  _player->Frame( );
  sendUpdate( false );
}

bool visimpl::PlayerComponent::isPlaying( ) const
{
  return _player != nullptr && _player->isPlaying( );
}

bool visimpl::PlayerComponent::isLooping( ) const
{
  return _player != nullptr && _player->loop( );
}

void visimpl::PlayerComponent::setPlaying( bool playing )
{
  if ( _player == nullptr ) return;
  if ( playing ) _player->Play( );
  else _player->Pause( );
}

void visimpl::PlayerComponent::nextStep( )
{
  if ( _player == nullptr ) return;
  _player->Pause( );
  _player->GoTo( _player->currentTime( ) + _player->deltaTime( ) );
  sendUpdate( false );
}

void visimpl::PlayerComponent::previousStep( )
{
  if ( _player == nullptr ) return;
  _player->Pause( );
  _player->GoTo( _player->currentTime( ) - _player->deltaTime( ) );
  sendUpdate( true );
}

void visimpl::PlayerComponent::stop( )
{
  if ( _player == nullptr ) return;
  _player->Stop( );
  sendUpdate( true );
}

void visimpl::PlayerComponent::loop( bool loop )
{
  if ( _player == nullptr ) return;
  _player->loop( loop );
}

void visimpl::PlayerComponent::playAt( float time )
{
  if ( _player == nullptr ) return;
  _player->PlayAtTime( time );
  sendUpdate( true );
}

void visimpl::PlayerComponent::restart( )
{
  if ( _player == nullptr ) return;
  _player->Stop( );
  _player->Play( );
  sendUpdate( true );
}

float visimpl::PlayerComponent::getUpdateDelay( ) const
{
  return _updateDelay;
}

void visimpl::PlayerComponent::setUpdateDelay( float updateDelay )
{
  _updateDelay = updateDelay;
}

const visimpl::PlayerComponentSignals&
visimpl::PlayerComponent::getSignals( ) const
{
  return _signals;
}

void visimpl::PlayerComponent::forceUpdate( )
{
  sendUpdate( true );
}

float visimpl::PlayerComponent::getElapsedTimeAfterUpdate( ) const
{
  if ( _player == nullptr ) return 0.0f;
  float relative = _elapsedTimeAfterUpdate / _updateDelay;
  return relative * _player->deltaTime( );
}
