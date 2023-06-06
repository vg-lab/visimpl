//
// Created by gaelr on 6/06/23.
//

#ifndef VISIMPL_VULKANWIDGET_H
#define VISIMPL_VULKANWIDGET_H

#include <QVulkanWindowRenderer>
#include <QVulkanDeviceFunctions>

class VulkanWindow : public QVulkanWindow
{

public:

  QVulkanWindowRenderer* createRenderer( ) override;

};

class VulkanWidget : public QVulkanWindowRenderer
{

  QVulkanWindow* _window;
  QVulkanDeviceFunctions* _vk;
  float _green;

public:

  explicit VulkanWidget(QVulkanWindow* window);

  void initResources( ) override;

  void initSwapChainResources( ) override;

  void releaseSwapChainResources( ) override;

  void releaseResources( ) override;

  void startNextFrame( ) override;

};


#endif //VISIMPL_VULKANWIDGET_H
