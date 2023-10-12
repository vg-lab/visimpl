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

#include "EventContainer.h"

#include <qgraphicseffect.h>

#include "ViSimplModel.h"

namespace visimpl
{

  EventContainer::EventContainer( const ViSimplModel& model , QWidget* parent )
    : QWidget( parent )
    , _model( model )
    , _layout( nullptr )
    , _fpsLabel( nullptr )
    , _currentTimeLabel( nullptr )
    , _views( )
    , _activations( )
  {
    _layout = new QGridLayout( this );
    _layout->setAlignment( Qt::AlignTop );
    _layout->setMargin( 0 );

    setLayout( _layout );

    _fpsLabel = new QLabel( this );
    _fpsLabel->setStyleSheet(
      "QLabel { background-color : #333;"
      "color : white;"
      "padding: 3px;"
      "margin: 10px;"
      " border-radius: 10px;}" );
    //_fpsLabel->setVisible( model.showFPS.as< bool >( ));
    _fpsLabel->setText("HOLA GUAPO OWO");
    _fpsLabel->setMaximumSize( 100 , 50 );

    _currentTimeLabel = new QLabel( this );
    _currentTimeLabel->setStyleSheet(
      "QLabel { background-color : #333;"
      "color : white;"
      "padding: 3px;"
      "margin: 10px;"
      " border-radius: 10px;}" );
    _currentTimeLabel->setVisible( model.showCurrentTime.as< bool >( ));
    _currentTimeLabel->setMaximumSize( 100 , 50 );

    _layout->addWidget( _currentTimeLabel , 0 , 0 , 1 , 9 );
    _layout->addWidget( _fpsLabel , 1 , 0 , 1 , 9 );

    connect( &model.showFPS , &Property::valueChanged ,
             _fpsLabel , [ this ]( const Property& p )
             { _fpsLabel->setVisible( p.as< bool >( )); } );

    connect( &model.showCurrentTime , &Property::valueChanged ,
             _currentTimeLabel , [ this ]( const Property& p )
             { _currentTimeLabel->setVisible( p.as< bool >( )); } );
  }

  void EventContainer::setEvents( simil::SubsetEventManager* events )
  {
    constexpr float DELTA_TIME = 0.125f;


    for ( auto& item: _views )
    {
      _layout->removeWidget( item.upperWidget );
      item.destroy( );
    }
    _views.clear( );
    _activations.clear( );

    auto colors = _model.defaultColorPalette.colors( );

    int row = 0;
    for ( const auto& eventName: events->eventNames( ))
    {
      QPixmap pixmap{ 20 , 20 };
      pixmap.fill( colors[ row ].name( ));
      auto colorLabel = new QLabel( );
      colorLabel->setPixmap( pixmap );

      QLabel* label = new QLabel( );
      label->setMaximumSize( 100 , 50 );
      label->setTextFormat( Qt::RichText );
      label->setStyleSheet(
        "QLabel { background-color : #333;"
        "color : white;"
        "padding: 3px;"
        "margin: 10px;"
        " border-radius: 10px;}" );

      label->setText( QString::fromStdString( eventName ));

      auto container = new QWidget( );
      auto labelLayout = new QHBoxLayout( );

      labelLayout->addWidget( colorLabel );
      labelLayout->addWidget( label );
      container->setLayout( labelLayout );

      _views.emplace_back( container , colorLabel , label );

      _layout->addWidget( container , row , 10 , 2 , 1 );

      auto optional = _model.getPlayer( );

      if ( optional.has_value( ))
      {
        auto player = optional.value( );
        const float totalTime = player->endTime( ) - player->startTime( );
        const auto activity = events->eventActivity(
          eventName , DELTA_TIME , totalTime );
        _activations.push_back( activity );
      }

      ++row;
    }

  }

  std::vector< bool > EventContainer::getActiveEventsAt( float time ) const
  {

    std::vector< bool > result( _views.size( ) , false );

    auto optional = _model.getPlayer( );
    if ( !optional.has_value( )) return result;
    auto player = optional.value( );

    float totalTime = player->endTime( ) - player->startTime( );
    double perc = time / totalTime;

    unsigned int counter = 0;
    for ( auto event: _activations )
    {
      unsigned int position = perc * event.size( );
      result[ counter ] = event[ position ];
      ++counter;
    }

    return result;
  }

  void EventContainer::refreshViewsVisibility( ) const
  {
    auto optional = _model.getPlayer( );
    if ( !optional.has_value( )) return;

    auto visibility = getActiveEventsAt( optional.value( )->currentTime( ));

    for ( size_t i = 0; i < _views.size( ); ++i )
    {
      auto& object = _views[ i ];
      auto effect = new QGraphicsOpacityEffect( object.upperWidget );
      effect->setOpacity( visibility[ i ] ? 1.0f : 0.5f );
      object.upperWidget->setGraphicsEffect( effect );
    }
  }

}