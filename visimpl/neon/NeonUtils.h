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
// Created by gaelr on 13/06/23.
//

#ifndef VISIMPL_NEONUTILS_H
#define VISIMPL_NEONUTILS_H

#include <engine/Engine.h>
#include <visimpl/neon/component/GlobalUpdaterComponent.h>
#include <visimpl/neon/component/PlayerComponent.h>
#include <visimpl/neon/component/PerformanceComponent.h>

#include <visimpl/ViSimplModel.h>
#include <visimpl/neon/NeonModel.h>

namespace visimpl
{

  class OpenGLWidget;

  struct ParticleVertexData
  {
    rush::Vec3f position;

    static neon::InputDescription getDescription( );

  };

  struct ParticleInstancePosition
  {
    rush::Vec3f position;
    float timestamp;

    static neon::InputDescription getDescription( );

  };

  struct ParticleInstanceTimestamp
  {
    float timestamp;

    static neon::InputDescription getDescription( );

  };

  struct PlaneVertexData
  {
    float index;

    static neon::InputDescription getDescription( );

  };

  struct PlaneInstanceData
  {
    rush::Vec3f first;
    rush::Vec3f second;
    rush::Vec3f third;
    rush::Vec3f fourth;

    static neon::InputDescription getDescription( );

  };

  std::shared_ptr< neon::ShaderProgram >
  createShader( neon::Application* application ,
                const std::string& name ,
                const std::string& vert ,
                const std::string& frag );

  NeonModel initVisimplRender( neon::Application* app ,
                               ViSimplModel& visimpl );

  std::shared_ptr< neon::Material >
  createParticleMaterial( neon::Application* app ,
                          std::shared_ptr< neon::FrameBuffer > frameBuffer );

  std::shared_ptr< neon::Material >
  createScreenMaterial( neon::Application* app ,
                        std::shared_ptr< neon::FrameBuffer > frameBuffer ,
                        const std::shared_ptr< neon::Texture >& accumulation ,
                        const std::shared_ptr< neon::Texture >& reveal );

  std::shared_ptr< neon::Material >
  createPlaneMaterial( neon::Application* app ,
                       std::shared_ptr< neon::FrameBuffer > frameBuffer );

  std::shared_ptr< neon::ShaderUniformDescriptor >
  getParticleModelUniformDescriptor( neon::Application* app );

  std::unique_ptr< neon::Model >
  createParticleModel( neon::Application* app ,
                       const std::shared_ptr< neon::Material >& material );

  std::shared_ptr< neon::Model >
  createScreenModel( neon::Application* app ,
                     const std::shared_ptr< neon::Material >& material );

  std::shared_ptr< neon::Model >
  createPlaneModel( neon::Application* app ,
                     const std::shared_ptr< neon::Material >& material );


  void initGameObjects( neon::Room* room ,
                        ViSimplModel& visimpl ,
                        NeonModel& model );

}

#endif //VISIMPL_NEONUTILS_H
