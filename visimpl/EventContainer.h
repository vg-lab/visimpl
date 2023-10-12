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

#ifndef VISIMPL_EVENTCONTAINER_H
#define VISIMPL_EVENTCONTAINER_H

#include <vector>

#include <QWidget>
#include <QGridLayout>
#include <QLabel>

#include <simil/SubsetEventManager.h>

namespace visimpl
{

  struct ViSimplModel;

  class EventContainer : public QWidget
  {

    struct EventView
    {
      QWidget* upperWidget;
      QLabel* colorLabel;
      QLabel* label;

      void destroy( )
      {
        delete upperWidget;
        delete colorLabel;
        delete label;
      }
    };

  Q_OBJECT

    const ViSimplModel& _model;

    QGridLayout* _layout;

    QLabel* _fpsLabel;
    QLabel* _currentTimeLabel;

    std::vector< EventView > _views;
    std::vector< std::vector< bool >> _activations;

  public:

    explicit EventContainer( const ViSimplModel& model ,
                             QWidget* parent = nullptr );

    void setEvents( simil::SubsetEventManager* manager );

    std::vector< bool > getActiveEventsAt( float time ) const;

    void refreshViewsVisibility( ) const;
  };

}


#endif //VISIMPL_EVENTCONTAINER_H
