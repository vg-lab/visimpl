//
// Created by gaelr on 6/06/23.
//

#include "VulkanWidget.h"

#include <vulkan/vulkan.h>

QVulkanWindowRenderer* VulkanWindow::createRenderer( )
{
  return new VulkanWidget( this );
}

VulkanWidget::VulkanWidget( QVulkanWindow* window )
  : _window( window )
  , _green( 1.0f )
{
}

void VulkanWidget::initResources( )
{
  QVulkanWindowRenderer::initResources( );
  _vk = _window->vulkanInstance( )->deviceFunctions( _window->device( ));
}

void VulkanWidget::initSwapChainResources( )
{
  qDebug() << "INIT SWAPCHAIN";
  QVulkanWindowRenderer::initSwapChainResources( );
}

void VulkanWidget::releaseSwapChainResources( )
{
  qDebug() << "RELEASE SWAPCHAIN";
  QVulkanWindowRenderer::releaseSwapChainResources( );
}

void VulkanWidget::releaseResources( )
{
  QVulkanWindowRenderer::releaseResources( );
}

void VulkanWidget::startNextFrame( )
{
  _green += 0.005f;
  if ( _green > 1.0f )
    _green = 0.0f;

  VkClearColorValue clearColor = {{ 0.0f , _green , 0.0f , 1.0f }};
  VkClearDepthStencilValue clearDS = { 1.0f , 0 };
  VkClearValue clearValues[2];
  memset( clearValues , 0 , sizeof( clearValues ));
  clearValues[ 0 ].color = clearColor;
  clearValues[ 1 ].depthStencil = clearDS;

  VkRenderPassBeginInfo rpBeginInfo;
  memset( &rpBeginInfo , 0 , sizeof( rpBeginInfo ));
  rpBeginInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
  rpBeginInfo.renderPass = _window->defaultRenderPass( );
  rpBeginInfo.framebuffer = _window->currentFramebuffer( );
  const QSize sz = _window->swapChainImageSize( );
  rpBeginInfo.renderArea.extent.width = sz.width( );
  rpBeginInfo.renderArea.extent.height = sz.height( );
  rpBeginInfo.clearValueCount = 2;
  rpBeginInfo.pClearValues = clearValues;
  VkCommandBuffer cmdBuf = _window->currentCommandBuffer( );
  _vk->vkCmdBeginRenderPass( cmdBuf , &rpBeginInfo , VK_SUBPASS_CONTENTS_INLINE );

  // Do nothing else. We will just clear to green, changing the component on
  // every invocation. This also helps verifying the rate to which the thread
  // is throttled to. (The elapsed time between startNextFrame calls should
  // typically be around 16 ms. Note that rendering is 2 frames ahead of what
  // is displayed.)

  _vk->vkCmdEndRenderPass( cmdBuf );

  _window->frameReady( );
  _window->requestUpdate( ); // render continuously, throttled by the presentation rate
}
