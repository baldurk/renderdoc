/******************************************************************************
 * The MIT License (MIT)
 *
 * Copyright (c) 2015-2026 Baldur Karlsson
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 ******************************************************************************/

#include "../vk_core.h"
#include "../vk_rendertext.h"
#include "core/settings.h"

RDOC_EXTERN_CONFIG(bool, Vulkan_Debug_VerboseCommandRecording);

///////////////////////////////////////////////////////////////////////////////////////
// WSI extension

VkResult WrappedVulkan::vkGetPhysicalDeviceSurfaceSupportKHR(VkPhysicalDevice physicalDevice,
                                                             uint32_t queueFamilyIndex,
                                                             VkSurfaceKHR surface,
                                                             VkBool32 *pSupported)
{
  return ObjDisp(physicalDevice)
      ->GetPhysicalDeviceSurfaceSupportKHR(Unwrap(physicalDevice), queueFamilyIndex,
                                           Unwrap(surface), pSupported);
}

VkResult WrappedVulkan::vkGetPhysicalDeviceSurfaceCapabilitiesKHR(
    VkPhysicalDevice physicalDevice, VkSurfaceKHR surface,
    VkSurfaceCapabilitiesKHR *pSurfaceCapabilities)
{
  return ObjDisp(physicalDevice)
      ->GetPhysicalDeviceSurfaceCapabilitiesKHR(Unwrap(physicalDevice), Unwrap(surface),
                                                pSurfaceCapabilities);
}

VkResult WrappedVulkan::vkGetPhysicalDeviceSurfaceFormatsKHR(VkPhysicalDevice physicalDevice,
                                                             VkSurfaceKHR surface,
                                                             uint32_t *pSurfaceFormatCount,
                                                             VkSurfaceFormatKHR *pSurfaceFormats)
{
  return ObjDisp(physicalDevice)
      ->GetPhysicalDeviceSurfaceFormatsKHR(Unwrap(physicalDevice), Unwrap(surface),
                                           pSurfaceFormatCount, pSurfaceFormats);
}

VkResult WrappedVulkan::vkGetPhysicalDeviceSurfacePresentModesKHR(VkPhysicalDevice physicalDevice,
                                                                  VkSurfaceKHR surface,
                                                                  uint32_t *pPresentModeCount,
                                                                  VkPresentModeKHR *pPresentModes)
{
  return ObjDisp(physicalDevice)
      ->GetPhysicalDeviceSurfacePresentModesKHR(Unwrap(physicalDevice), Unwrap(surface),
                                                pPresentModeCount, pPresentModes);
}

#if defined(VK_USE_PLATFORM_WIN32_KHR)

VkResult WrappedVulkan::vkGetDeviceGroupSurfacePresentModes2EXT(
    VkDevice device, const VkPhysicalDeviceSurfaceInfo2KHR *pSurfaceInfo,
    VkDeviceGroupPresentModeFlagsKHR *pModes)
{
  VkPhysicalDeviceSurfaceInfo2KHR unwrapped = *pSurfaceInfo;
  unwrapped.surface = Unwrap(unwrapped.surface);

  return ObjDisp(device)->GetDeviceGroupSurfacePresentModes2EXT(Unwrap(device), &unwrapped, pModes);
}

VkResult WrappedVulkan::vkAcquireFullScreenExclusiveModeEXT(VkDevice device, VkSwapchainKHR swapchain)
{
  return ObjDisp(device)->AcquireFullScreenExclusiveModeEXT(Unwrap(device), Unwrap(swapchain));
}

VkResult WrappedVulkan::vkReleaseFullScreenExclusiveModeEXT(VkDevice device, VkSwapchainKHR swapchain)
{
  return ObjDisp(device)->ReleaseFullScreenExclusiveModeEXT(Unwrap(device), Unwrap(swapchain));
}

VkResult WrappedVulkan::vkGetPhysicalDeviceSurfacePresentModes2EXT(
    VkPhysicalDevice physicalDevice, const VkPhysicalDeviceSurfaceInfo2KHR *pSurfaceInfo,
    uint32_t *pPresentModeCount, VkPresentModeKHR *pPresentModes)
{
  VkPhysicalDeviceSurfaceInfo2KHR unwrapped = *pSurfaceInfo;
  unwrapped.surface = Unwrap(unwrapped.surface);

  return ObjDisp(physicalDevice)
      ->GetPhysicalDeviceSurfacePresentModes2EXT(Unwrap(physicalDevice), &unwrapped,
                                                 pPresentModeCount, pPresentModes);
}
#endif

VkResult WrappedVulkan::vkGetPhysicalDeviceSurfaceCapabilities2EXT(
    VkPhysicalDevice physicalDevice, VkSurfaceKHR surface,
    VkSurfaceCapabilities2EXT *pSurfaceCapabilities)
{
  return ObjDisp(physicalDevice)
      ->GetPhysicalDeviceSurfaceCapabilities2EXT(Unwrap(physicalDevice), Unwrap(surface),
                                                 pSurfaceCapabilities);
}

VkResult WrappedVulkan::vkDisplayPowerControlEXT(VkDevice device, VkDisplayKHR display,
                                                 const VkDisplayPowerInfoEXT *pDisplayPowerInfo)
{
  // displays are not wrapped
  return ObjDisp(device)->DisplayPowerControlEXT(Unwrap(device), display, pDisplayPowerInfo);
}

VkResult WrappedVulkan::vkGetSwapchainCounterEXT(VkDevice device, VkSwapchainKHR swapchain,
                                                 VkSurfaceCounterFlagBitsEXT counter,
                                                 uint64_t *pCounterValue)
{
  return ObjDisp(device)->GetSwapchainCounterEXT(Unwrap(device), Unwrap(swapchain), counter,
                                                 pCounterValue);
}

VkResult WrappedVulkan::vkRegisterDeviceEventEXT(VkDevice device,
                                                 const VkDeviceEventInfoEXT *pDeviceEventInfo,
                                                 const VkAllocationCallbacks *, VkFence *pFence)
{
  // for now we emulate this on replay as just a regular fence create, since we don't faithfully
  // replay sync events anyway.
  VkResult ret;
  SERIALISE_TIME_CALL(ret = ObjDisp(device)->RegisterDeviceEventEXT(
                          Unwrap(device), pDeviceEventInfo, NULL, pFence));

  if(ret == VK_SUCCESS)
  {
    ResourceId id = GetResourceManager()->WrapResource(ResourceId(), Unwrap(device), *pFence);

    if(IsCaptureMode(m_State))
    {
      Chunk *chunk = NULL;

      {
        CACHE_THREAD_SERIALISER();

        VkFenceCreateInfo createInfo = {
            VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
            NULL,
            VK_FENCE_CREATE_SIGNALED_BIT,
        };

        SCOPED_SERIALISE_CHUNK(VulkanChunk::vkRegisterDeviceEventEXT);
        Serialise_vkCreateFence(ser, device, &createInfo, NULL, pFence);

        chunk = scope.Get();
      }

      VkResourceRecord *record = GetResourceManager()->AddResourceRecord(*pFence);
      record->AddChunk(chunk);
    }
  }

  return ret;
}

VkResult WrappedVulkan::vkRegisterDisplayEventEXT(VkDevice device, VkDisplayKHR display,
                                                  const VkDisplayEventInfoEXT *pDisplayEventInfo,
                                                  const VkAllocationCallbacks *, VkFence *pFence)
{
  // for now we emulate this on replay as just a regular fence create, since we don't faithfully
  // replay sync events anyway.
  VkResult ret;
  SERIALISE_TIME_CALL(ret = ObjDisp(device)->RegisterDisplayEventEXT(
                          Unwrap(device), display, pDisplayEventInfo, NULL, pFence));

  if(ret == VK_SUCCESS)
  {
    ResourceId id = GetResourceManager()->WrapResource(ResourceId(), Unwrap(device), *pFence);

    if(IsCaptureMode(m_State))
    {
      Chunk *chunk = NULL;

      {
        CACHE_THREAD_SERIALISER();

        VkFenceCreateInfo createInfo = {
            VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
            NULL,
            VK_FENCE_CREATE_SIGNALED_BIT,
        };

        SCOPED_SERIALISE_CHUNK(VulkanChunk::vkRegisterDisplayEventEXT);
        Serialise_vkCreateFence(ser, device, &createInfo, NULL, pFence);

        chunk = scope.Get();
      }

      VkResourceRecord *record = GetResourceManager()->AddResourceRecord(*pFence);
      record->AddChunk(chunk);
    }
  }

  return ret;
}

template <typename SerialiserType>
bool WrappedVulkan::Serialise_vkGetSwapchainImagesKHR(SerialiserType &ser, VkDevice device,
                                                      VkSwapchainKHR swapchain, uint32_t *pCount,
                                                      VkImage *pSwapchainImages)
{
  SERIALISE_ELEMENT(device);
  SERIALISE_ELEMENT_LOCAL(Swapchain, GetResID(swapchain)).TypedAs("VkSwapchainKHR"_lit).Important();
  SERIALISE_ELEMENT_LOCAL(SwapchainImageIndex, *pCount).Important();
  SERIALISE_ELEMENT_LOCAL(SwapchainImage, GetResID(*pSwapchainImages)).TypedAs("VkImage"_lit);

  SERIALISE_CHECK_READ_ERRORS();

  if(IsReplayingAndReading())
  {
    SwapchainInfo &swapInfo = m_CreationInfo.m_SwapChain[Swapchain];

    GetResourceManager()->WrapResource(SwapchainImage, Unwrap(device),
                                       swapInfo.images[SwapchainImageIndex].userSwapImage);

    m_CreationInfo.m_Names[GetResID(swapInfo.images[SwapchainImageIndex].userSwapImage)] =
        StringFormat::Fmt("Presentable Image %u", SwapchainImageIndex);

    {
      LockedImageStateRef state =
          InsertImageState(swapInfo.images[SwapchainImageIndex].userSwapImage,
                           GetResID(swapInfo.images[SwapchainImageIndex].userSwapImage),
                           ImageInfo(swapInfo.imageInfo), eFrameRef_Unknown);
      state->isMemoryBound = true;
    }

    RDCASSERT(SwapchainImageIndex < swapInfo.images.size(), SwapchainImageIndex,
              swapInfo.images.size());

    AddResource(SwapchainImage, ResourceType::SwapchainImage, "Swapchain Image");
    DerivedResource(device, SwapchainImage);

    // do this one manually since there's no live version of the swapchain, and DerivedResource()
    // assumes we're passing it a live ID (or live resource)
    GetResourceDesc(Swapchain).derivedResources.push_back(SwapchainImage);
    GetResourceDesc(SwapchainImage).parentResources.push_back(Swapchain);

    m_CreationInfo.m_Image[GetResID(swapInfo.images[SwapchainImageIndex].userSwapImage)] =
        m_CreationInfo.m_Image[Swapchain];
  }

  return true;
}

VkResult WrappedVulkan::vkGetSwapchainImagesKHR(VkDevice device, VkSwapchainKHR swapchain,
                                                uint32_t *pCount, VkImage *pSwapchainImages)
{
  // make sure we always get the size
  uint32_t dummySize = 0;
  if(pCount == NULL)
    pCount = &dummySize;

  VkResult ret;
  SERIALISE_TIME_CALL(ret = ObjDisp(device)->GetSwapchainImagesKHR(
                          Unwrap(device), Unwrap(swapchain), pCount, pSwapchainImages));

  // during swapchain create this function is called once to initialise and wrap the images,
  // thereafter we just return the already wrapped image handles. When descriptor buffers are
  // enabled we are wrapping fake images we created to be able to descriptor-ise as well as
  // initialising the real image handles
  if(pSwapchainImages && IsCaptureMode(m_State))
  {
    uint32_t numImages = *pCount;

    VkResourceRecord *swapRecord = GetRecord(swapchain);

    const bool fakeBackbuffers = ForceBDA();

    for(uint32_t i = 0; i < numImages; i++)
    {
      // for descriptor buffers or AS, if we already have the unwrapped real image then we've fully
      // initialised so we can return the user swap image
      if(fakeBackbuffers && swapRecord->swapInfo->images[i].unwrappedRealSwapImage != VK_NULL_HANDLE)
      {
        pSwapchainImages[i] = swapRecord->swapInfo->images[i].userSwapImage;
      }
      // if we're not using fake backbuffers and we've fetched & wrapped the user swap image we
      // can also return that too.
      else if(!fakeBackbuffers && swapRecord->swapInfo->images[i].userSwapImage != VK_NULL_HANDLE)
      {
        pSwapchainImages[i] = swapRecord->swapInfo->images[i].userSwapImage;
      }
      else
      {
        VkImage imageToWrap = pSwapchainImages[i];

        // if using fake backbuffers, we store the real swapchain image and wrap our fake
        if(fakeBackbuffers)
        {
          swapRecord->swapInfo->images[i].unwrappedRealSwapImage = pSwapchainImages[i];
          imageToWrap = swapRecord->swapInfo->images[i].userSwapImage;
          RDCASSERT(imageToWrap != VK_NULL_HANDLE);
        }

        ResourceId id = GetResourceManager()->WrapResource(ResourceId(), Unwrap(device), imageToWrap);

        Chunk *chunk = NULL;

        {
          CACHE_THREAD_SERIALISER();

          SCOPED_SERIALISE_CHUNK(VulkanChunk::vkGetSwapchainImagesKHR);
          Serialise_vkGetSwapchainImagesKHR(ser, device, swapchain, &i, &imageToWrap);

          chunk = scope.Get();
        }

        VkResourceRecord *record = GetResourceManager()->AddResourceRecord(imageToWrap);
        VkResourceRecord *swaprecord = GetRecord(swapchain);

        record->InternalResource = true;

        record->AddParent(swaprecord);

        record->resInfo = new ResourceInfo();
        record->resInfo->imageInfo = swaprecord->swapInfo->imageInfo;

        // note we add the chunk to the swap record, that way when the swapchain is created it will
        // always create all of its images on replay. The image's record is kept around for
        // reference tracking and any other chunks. Because it has a parent relationship on the
        // swapchain, if the image is referenced the swapchain (and thus all the getimages) will be
        // included.
        swaprecord->AddChunk(chunk);

        pSwapchainImages[i] = imageToWrap;
      }
    }
  }

  return ret;
}

VkResult WrappedVulkan::vkAcquireNextImageKHR(VkDevice device, VkSwapchainKHR swapchain,
                                              uint64_t timeout, VkSemaphore semaphore,
                                              VkFence fence, uint32_t *pImageIndex)
{
  return ObjDisp(device)->AcquireNextImageKHR(Unwrap(device), Unwrap(swapchain), timeout,
                                              Unwrap(semaphore), Unwrap(fence), pImageIndex);
}

template <typename SerialiserType>
bool WrappedVulkan::Serialise_vkCreateSwapchainKHR(SerialiserType &ser, VkDevice device,
                                                   const VkSwapchainCreateInfoKHR *pCreateInfo,
                                                   const VkAllocationCallbacks *pAllocator,
                                                   VkSwapchainKHR *pSwapChain)
{
  SERIALISE_ELEMENT(device);
  SERIALISE_ELEMENT_LOCAL(CreateInfo, *pCreateInfo).Important();
  SERIALISE_ELEMENT_OPT(pAllocator);
  SERIALISE_ELEMENT_LOCAL(SwapChain, GetResID(*pSwapChain)).TypedAs("VkSwapchainKHR"_lit);

  uint32_t NumImages = 0;

  if(IsCaptureMode(m_State))
  {
    VkResult vkr = VK_SUCCESS;

    vkr = ObjDisp(device)->GetSwapchainImagesKHR(Unwrap(device), Unwrap(*pSwapChain), &NumImages,
                                                 NULL);
    CHECK_VKR(this, vkr);
  }

  SERIALISE_ELEMENT(NumImages);

  rdcarray<OpaqueDataForSerialising> opaqueDataFetch;

  rdcarray<VkOpaqueCaptureDescriptorDataCreateInfoEXT> opaqueData;
  rdcarray<uint64_t> imageMemOffsets;
  uint64_t opaqueMemAddress = 0;

  const bool fakeBackbuffers = ForceBDA();

  if(IsCaptureMode(m_State) && fakeBackbuffers)
  {
    if(DescriptorBuffers())
    {
      opaqueDataFetch.resize(NumImages);
      opaqueData.resize(NumImages);
    }
    imageMemOffsets.resize(NumImages);

    for(uint32_t i = 0; i < NumImages; i++)
    {
      if(DescriptorBuffers())
      {
        opaqueDataFetch[i].fillUnwrapped(device,
                                         GetRecord(*pSwapChain)->swapInfo->images[i].userSwapImage,
                                         m_DescriptorBufferProperties);
        opaqueData[i] = opaqueDataFetch[i];
      }
      imageMemOffsets[i] = GetRecord(*pSwapChain)->swapInfo->images[i].fakeImageMemoryOffset;
    }

    VkDeviceMemoryOpaqueCaptureAddressInfo getInfo = {
        VK_STRUCTURE_TYPE_DEVICE_MEMORY_OPAQUE_CAPTURE_ADDRESS_INFO,
        NULL,
        Unwrap(GetRecord(*pSwapChain)->swapInfo->imageMemory),
    };

    opaqueMemAddress = ObjDisp(device)->GetDeviceMemoryOpaqueCaptureAddress(Unwrap(device), &getInfo);
  }

  if(ser.VersionAtLeast(0x17))
  {
    SERIALISE_ELEMENT(opaqueData).Hidden();
    SERIALISE_ELEMENT(imageMemOffsets).Hidden();
    SERIALISE_ELEMENT(opaqueMemAddress).Hidden();
  }

  SERIALISE_CHECK_READ_ERRORS();

  if(IsReplayingAndReading())
  {
    SwapchainInfo &swapinfo = m_CreationInfo.m_SwapChain[SwapChain];

    AddResource(SwapChain, ResourceType::SwapchainImage, "Swapchain");
    DerivedResource(device, SwapChain);

    swapinfo.imageInfo = ImageInfo(CreateInfo);

    swapinfo.concurrent = (CreateInfo.imageSharingMode == VK_SHARING_MODE_CONCURRENT);
    swapinfo.shared = (CreateInfo.presentMode == VK_PRESENT_MODE_SHARED_DEMAND_REFRESH_KHR ||
                       CreateInfo.presentMode == VK_PRESENT_MODE_SHARED_CONTINUOUS_REFRESH_KHR);

    swapinfo.images.resize(NumImages);

    VkImageCreateFlags imageFlags = DefaultImageCreateFlags();

    if(CreateInfo.flags & VK_SWAPCHAIN_CREATE_MUTABLE_FORMAT_BIT_KHR)
      imageFlags |= VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT;

    VkImageCreateInfo imInfo = {
        VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
        NULL,
        imageFlags,
        VK_IMAGE_TYPE_2D,
        CreateInfo.imageFormat,
        {CreateInfo.imageExtent.width, CreateInfo.imageExtent.height, 1},
        1,
        CreateInfo.imageArrayLayers,
        VK_SAMPLE_COUNT_1_BIT,
        VK_IMAGE_TILING_OPTIMAL,
        VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT |
            VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT | CreateInfo.imageUsage,
        CreateInfo.imageSharingMode,
        CreateInfo.queueFamilyIndexCount,
        CreateInfo.pQueueFamilyIndices,
        VK_IMAGE_LAYOUT_UNDEFINED,
    };

    if(CreateInfo.imageSharingMode == VK_SHARING_MODE_CONCURRENT)
    {
      uint32_t *queueFamiles = (uint32_t *)CreateInfo.pQueueFamilyIndices;
      for(uint32_t q = 0; q < CreateInfo.queueFamilyIndexCount; q++)
        queueFamiles[q] = m_QueueRemapping[queueFamiles[q]][0].family;
    }

    uint32_t memIndices = ~0U;
    uint64_t memSize = 0;

    rdcarray<VkImage> ims;
    ims.resize(NumImages);

    for(uint32_t i = 0; i < NumImages; i++)
    {
      if(DescriptorBuffers())
      {
        RDCASSERT(i < opaqueData.size(), i, opaqueData.size());
        imInfo.pNext = &opaqueData[i];
      }

      VkResult vkr = ObjDisp(device)->CreateImage(Unwrap(device), &imInfo, NULL, &ims[i]);
      CHECK_VKR(this, vkr);

      if(vkr != VK_SUCCESS)
      {
        SET_ERROR_RESULT(m_FailedReplayResult, ResultCode::APIReplayFailed,
                         "Failed creating fake backbuffer textures, VkResult: %s",
                         ToStr(vkr).c_str());
        return false;
      }

      VkMemoryRequirements mrq = {0};
      ObjDisp(device)->GetImageMemoryRequirements(Unwrap(device), ims[i], &mrq);

      memSize = AlignUp(memSize, mrq.alignment);

      if(i < imageMemOffsets.size())
      {
        RDCASSERT(imageMemOffsets[i] == memSize);
      }
      else
      {
        RDCASSERT(imageMemOffsets.size() == i);
        imageMemOffsets.push_back(memSize);
      }

      memSize += mrq.size;
      memIndices &= mrq.memoryTypeBits;
    }

    VkDeviceMemory mem = VK_NULL_HANDLE;
    ResourceId memid;

    for(uint32_t i = 0; i < NumImages; i++)
    {
      VkMemoryAllocateInfo allocInfo = {
          VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
          NULL,
          memSize,
          GetGPULocalMemoryIndex(memIndices),
      };

      VkMemoryAllocateFlagsInfo memFlags = {VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_FLAGS_INFO};
      VkMemoryOpaqueCaptureAddressAllocateInfo memoryDeviceAddress = {
          VK_STRUCTURE_TYPE_MEMORY_OPAQUE_CAPTURE_ADDRESS_ALLOCATE_INFO,
      };
      if(fakeBackbuffers && opaqueMemAddress)
      {
        allocInfo.pNext = &memFlags;
        memFlags.flags = VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT |
                         VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT;

        memFlags.pNext = &memoryDeviceAddress;
        memoryDeviceAddress.opaqueCaptureAddress = opaqueMemAddress;
      }

      VkResult vkr;
      if(mem == VK_NULL_HANDLE)
      {
        vkr = ObjDisp(device)->AllocateMemory(Unwrap(device), &allocInfo, NULL, &mem);
        CHECK_VKR(this, vkr);

        if(vkr != VK_SUCCESS)
        {
          SET_ERROR_RESULT(m_FailedReplayResult, ResultCode::APIReplayFailed,
                           "Failed allocating fake backbuffer texture memory, VkResult: %s",
                           ToStr(vkr).c_str());
          return false;
        }

        memid = GetResourceManager()->WrapResource(ResourceId(), Unwrap(device), mem);
      }

      vkr = ObjDisp(device)->BindImageMemory(Unwrap(device), ims[i], Unwrap(mem), imageMemOffsets[i]);
      CHECK_VKR(this, vkr);

      // image will be wrapped and be added as a live resource separately in
      // Serialise_vkGetSwapChainImagesKHR memory doesn't have a live ID

      swapinfo.images[i].userSwapImage = ims[i];

      // fill out image info so we track resource state barriers
      // sneaky-cheeky use of the swapchain's ID here (it's not a live ID because
      // we don't create a live swapchain). This will be picked up in
      // Serialise_vkGetSwapchainImagesKHR to set the data for the live IDs on the
      // swapchain images.
      VulkanCreationInfo::Image &iminfo = m_CreationInfo.m_Image[SwapChain];
      iminfo.type = VK_IMAGE_TYPE_2D;
      iminfo.format = CreateInfo.imageFormat;
      iminfo.extent.width = CreateInfo.imageExtent.width;
      iminfo.extent.height = CreateInfo.imageExtent.height;
      iminfo.extent.depth = 1;
      iminfo.mipLevels = 1;
      iminfo.arrayLayers = CreateInfo.imageArrayLayers;
      iminfo.usage = (VkImageUsageFlagBits2KHR)CreateInfo.imageUsage;
      iminfo.creationFlags =
          TextureCategory::ShaderRead | TextureCategory::ColorTarget | TextureCategory::SwapBuffer;
      iminfo.cube = false;
      iminfo.samples = VK_SAMPLE_COUNT_1_BIT;
    }
  }

  return true;
}

void WrappedVulkan::WrapAndProcessCreatedSwapchain(VkDevice device,
                                                   const VkSwapchainCreateInfoKHR *pCreateInfo,
                                                   VkSwapchainKHR *pSwapChain)
{
  ResourceId id = GetResourceManager()->WrapResource(ResourceId(), Unwrap(device), *pSwapChain);

  if(IsCaptureMode(m_State))
  {
    Chunk *chunk = NULL;

    VkResourceRecord *record = GetResourceManager()->AddResourceRecord(*pSwapChain);

    record->swapInfo = new SwapchainInfo();
    SwapchainInfo &swapInfo = *record->swapInfo;

    // sneaky casting of window handle into record
    swapInfo.wndHandle = ((PackedWindowHandle *)GetRecord(pCreateInfo->surface))->handle;

    {
      SCOPED_LOCK(m_SwapLookupLock);
      m_SwapLookup[swapInfo.wndHandle] = *pSwapChain;
    }

    swapInfo.imageInfo = ImageInfo(*pCreateInfo);

    swapInfo.concurrent = (pCreateInfo->imageSharingMode == VK_SHARING_MODE_CONCURRENT);
    swapInfo.shared = (pCreateInfo->presentMode == VK_PRESENT_MODE_SHARED_DEMAND_REFRESH_KHR ||
                       pCreateInfo->presentMode == VK_PRESENT_MODE_SHARED_CONTINUOUS_REFRESH_KHR);

    uint32_t numSwapImages = 0;
    VkResult vkr;

    vkr = ObjDisp(device)->GetSwapchainImagesKHR(Unwrap(device), Unwrap(*pSwapChain),
                                                 &numSwapImages, NULL);
    CHECK_VKR(this, vkr);

    swapInfo.images.resize(numSwapImages);

    const bool fakeBackbuffers = ForceBDA();

    // create fake images and memory if we're using descriptor buffers so that the user's handles
    // that views and descriptors are created from are replayable
    if(fakeBackbuffers)
    {
      VkImageCreateFlags imageFlags = DefaultImageCreateFlags();

      if(pCreateInfo->flags & VK_SWAPCHAIN_CREATE_MUTABLE_FORMAT_BIT_KHR)
        imageFlags |= VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT;

      VkImageCreateInfo imInfo = {
          VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
          NULL,
          imageFlags,
          VK_IMAGE_TYPE_2D,
          pCreateInfo->imageFormat,
          {pCreateInfo->imageExtent.width, pCreateInfo->imageExtent.height, 1},
          1,
          pCreateInfo->imageArrayLayers,
          VK_SAMPLE_COUNT_1_BIT,
          VK_IMAGE_TILING_OPTIMAL,
          // we add SAMPLED_BIT to help hint that views created should be capture/replayable (as
          // this could be used for a descriptor)
          VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT |
              VK_IMAGE_USAGE_SAMPLED_BIT | pCreateInfo->imageUsage,
          pCreateInfo->imageSharingMode,
          pCreateInfo->queueFamilyIndexCount,
          pCreateInfo->pQueueFamilyIndices,
          VK_IMAGE_LAYOUT_UNDEFINED,
      };

      uint64_t memOffs = 0;
      uint32_t memIndices = ~0U;
      for(uint32_t i = 0; i < numSwapImages; i++)
      {
        vkr = ObjDisp(device)->CreateImage(Unwrap(device), &imInfo, NULL,
                                           &swapInfo.images[i].userSwapImage);
        CHECK_VKR(this, vkr);

        NameVulkanObject(swapInfo.imageMemory,
                         StringFormat::Fmt("Swapchain %s Fake Image %u",
                                           ToStr(record->GetResourceID()).c_str(), i));

        if(vkr != VK_SUCCESS)
        {
          RDCERR("Failed creating fake backbuffer textures, VkResult: %s", ToStr(vkr).c_str());
          return;
        }

        // we don't wrap the image, vkGetSwapchainImagesKHR below will do that

        VkMemoryRequirements mrq = {0};
        ObjDisp(device)->GetImageMemoryRequirements(Unwrap(device),
                                                    swapInfo.images[i].userSwapImage, &mrq);

        memOffs = AlignUp(memOffs, mrq.alignment);
        swapInfo.images[i].fakeImageMemoryOffset = memOffs;

        memOffs += mrq.size;
        memIndices &= mrq.memoryTypeBits;
      }

      VkMemoryAllocateFlagsInfo memFlags = {
          VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_FLAGS_INFO,
          NULL,
          VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT | VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT,
      };
      VkMemoryAllocateInfo allocInfo = {
          VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
          &memFlags,
          memOffs,
          GetGPULocalMemoryIndex(memIndices),
      };

      vkr = ObjDisp(device)->AllocateMemory(Unwrap(device), &allocInfo, NULL, &swapInfo.imageMemory);
      CHECK_VKR(this, vkr);

      NameVulkanObject(
          swapInfo.imageMemory,
          StringFormat::Fmt("Swapchain %s Fake Memory", ToStr(record->GetResourceID()).c_str()));

      if(vkr != VK_SUCCESS)
      {
        RDCERR("Failed allocating fake backbuffer texture memory, VkResult: %s", ToStr(vkr).c_str());
        return;
      }

      GetResourceManager()->WrapResource(ResourceId(), Unwrap(device), swapInfo.imageMemory);
      GetResourceManager()->SetInternalResource(GetResID(swapInfo.imageMemory));

      for(uint32_t i = 0; i < numSwapImages; i++)
      {
        vkr = ObjDisp(device)->BindImageMemory(Unwrap(device), swapInfo.images[i].userSwapImage,
                                               Unwrap(swapInfo.imageMemory),
                                               swapInfo.images[i].fakeImageMemoryOffset);
        CHECK_VKR(this, vkr);
      }
    }

    {
      CACHE_THREAD_SERIALISER();

      SCOPED_SERIALISE_CHUNK(VulkanChunk::vkCreateSwapchainKHR);
      Serialise_vkCreateSwapchainKHR(ser, device, pCreateInfo, NULL, pSwapChain);

      chunk = scope.Get();
    }
    record->AddChunk(chunk);

    const VkDevDispatchTable *vt = ObjDisp(device);

    {
      VkAttachmentDescription attDesc = {
          0,
          pCreateInfo->imageFormat,
          VK_SAMPLE_COUNT_1_BIT,
          VK_ATTACHMENT_LOAD_OP_LOAD,
          VK_ATTACHMENT_STORE_OP_STORE,
          VK_ATTACHMENT_LOAD_OP_DONT_CARE,
          VK_ATTACHMENT_STORE_OP_DONT_CARE,
          VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
          VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
      };

      VkAttachmentReference attRef = {0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};

      VkSubpassDescription sub = {
          0,    VK_PIPELINE_BIND_POINT_GRAPHICS,
          0,    NULL,       // inputs
          1,    &attRef,    // color
          NULL,             // resolve
          NULL,             // depth-stencil
          0,    NULL,       // preserve
      };

      VkRenderPassCreateInfo rpinfo = {
          VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO,
          NULL,
          0,
          1,
          &attDesc,
          1,
          &sub,
          0,
          NULL,    // dependencies
      };

      vkr = vt->CreateRenderPass(Unwrap(device), &rpinfo, NULL, &swapInfo.rp);
      CHECK_VKR(this, vkr);

      GetResourceManager()->WrapResource(ResourceId(), Unwrap(device), swapInfo.rp);
      GetResourceManager()->SetInternalResource(GetResID(swapInfo.rp));

      NameVulkanObject(swapInfo.rp,
                       StringFormat::Fmt("Swapchain %s RP", ToStr(record->GetResourceID()).c_str()));
    }

    // serialise out the swap chain images
    {
      rdcarray<VkImage> images;
      images.resize(numSwapImages);

      // go through our own function so we assign these images IDs
      vkr = vkGetSwapchainImagesKHR(device, *pSwapChain, &numSwapImages, images.data());
      CHECK_VKR(this, vkr);

      for(uint32_t i = 0; i < numSwapImages; i++)
      {
        SwapchainInfo::SwapImage &swapImInfo = swapInfo.images[i];

        // memory doesn't exist for genuine WSI created images
        swapImInfo.userSwapImage = images[i];

        ResourceId imid = GetResID(images[i]);

        VkImageSubresourceRange range;
        range.baseMipLevel = range.baseArrayLayer = 0;
        range.levelCount = 1;
        range.layerCount = pCreateInfo->imageArrayLayers;
        range.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;

        // fill out image info so we track resource state barriers
        {
          LockedImageStateRef state = InsertImageState(
              images[i], imid, GetRecord(images[i])->resInfo->imageInfo, eFrameRef_None);
          state->isMemoryBound = true;
        }

        // take a command buffer and steal it
        swapImInfo.cmd = GetNextCmd();
        RemovePendingCommandBuffer(swapImInfo.cmd);

        {
          VkFenceCreateInfo fenceInfo = {VK_STRUCTURE_TYPE_FENCE_CREATE_INFO, NULL,
                                         VK_FENCE_CREATE_SIGNALED_BIT};

          vkr = ObjDisp(device)->CreateFence(Unwrap(device), &fenceInfo, NULL, &swapImInfo.fence);
          CHECK_VKR(this, vkr);

          GetResourceManager()->WrapResource(ResourceId(), Unwrap(device), swapImInfo.fence);
          GetResourceManager()->SetInternalResource(GetResID(swapImInfo.fence));
        }

        {
          VkSemaphoreCreateInfo semInfo = {VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};

          vkr = ObjDisp(device)->CreateSemaphore(Unwrap(device), &semInfo, NULL,
                                                 &swapImInfo.overlaydone);
          CHECK_VKR(this, vkr);

          GetResourceManager()->WrapResource(ResourceId(), Unwrap(device), swapImInfo.overlaydone);
          GetResourceManager()->SetInternalResource(GetResID(swapImInfo.overlaydone));
        }

        VkImage renderImage = Unwrap(images[i]);
        if(swapImInfo.unwrappedRealSwapImage != VK_NULL_HANDLE)
          renderImage = swapImInfo.unwrappedRealSwapImage;

        {
          VkImageViewCreateInfo info = {
              VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
              NULL,
              DefaultImageViewCreateFlags(),
              renderImage,
              VK_IMAGE_VIEW_TYPE_2D,
              pCreateInfo->imageFormat,
              {VK_COMPONENT_SWIZZLE_IDENTITY, VK_COMPONENT_SWIZZLE_IDENTITY,
               VK_COMPONENT_SWIZZLE_IDENTITY, VK_COMPONENT_SWIZZLE_IDENTITY},
              {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1},
          };

          vkr = vt->CreateImageView(Unwrap(device), &info, NULL, &swapImInfo.view);
          CHECK_VKR(this, vkr);

          GetResourceManager()->WrapResource(ResourceId(), Unwrap(device), swapImInfo.view);
          GetResourceManager()->SetInternalResource(GetResID(swapImInfo.view));

          NameVulkanObject(swapInfo.rp, StringFormat::Fmt("Swapchain %s image view %u",
                                                          ToStr(record->GetResourceID()).c_str(), i));

          VkFramebufferCreateInfo fbinfo = {
              VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO,
              NULL,
              0,
              Unwrap(swapInfo.rp),
              1,
              UnwrapPtr(swapImInfo.view),
              (uint32_t)pCreateInfo->imageExtent.width,
              (uint32_t)pCreateInfo->imageExtent.height,
              1,
          };

          vkr = vt->CreateFramebuffer(Unwrap(device), &fbinfo, NULL, &swapImInfo.fb);
          CHECK_VKR(this, vkr);

          GetResourceManager()->WrapResource(ResourceId(), Unwrap(device), swapImInfo.fb);
          GetResourceManager()->SetInternalResource(GetResID(swapImInfo.fb));

          NameVulkanObject(swapInfo.rp, StringFormat::Fmt("Swapchain %s FB %u",
                                                          ToStr(record->GetResourceID()).c_str(), i));
        }
      }
    }
  }
}

VkResult WrappedVulkan::vkCreateSwapchainKHR(VkDevice device,
                                             const VkSwapchainCreateInfoKHR *pCreateInfo,
                                             const VkAllocationCallbacks *,
                                             VkSwapchainKHR *pSwapChain)
{
  VkSwapchainCreateInfoKHR createInfo = *pCreateInfo;

  // make sure we can readback to get the screenshot, and render to it for the text overlay
  createInfo.imageUsage |= VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

  // if the surface supports them, add usage bits we don't need to look more like normal images
  // (which is important when patching imageless framebuffer usage)
  VkSurfaceCapabilitiesKHR surfCap = {};
  ObjDisp(m_PhysicalDevice)
      ->GetPhysicalDeviceSurfaceCapabilitiesKHR(Unwrap(m_PhysicalDevice),
                                                Unwrap(createInfo.surface), &surfCap);
  if(surfCap.supportedUsageFlags & VK_IMAGE_USAGE_SAMPLED_BIT)
    createInfo.imageUsage |= VK_IMAGE_USAGE_SAMPLED_BIT;
  if(surfCap.supportedUsageFlags & VK_IMAGE_USAGE_TRANSFER_DST_BIT)
    createInfo.imageUsage |= VK_IMAGE_USAGE_TRANSFER_DST_BIT;

  // remove deferred allocation flag so we can process images immediately
  createInfo.flags &= ~VK_SWAPCHAIN_CREATE_DEFERRED_MEMORY_ALLOCATION_BIT_KHR;

  createInfo.surface = Unwrap(createInfo.surface);
  createInfo.oldSwapchain = Unwrap(createInfo.oldSwapchain);

  VkResult ret = ObjDisp(device)->CreateSwapchainKHR(Unwrap(device), &createInfo, NULL, pSwapChain);

  if(ret == VK_SUCCESS)
    WrapAndProcessCreatedSwapchain(device, pCreateInfo, pSwapChain);

  return ret;
}

template <typename SerialiserType>
bool WrappedVulkan::Serialise_vkQueuePresentKHR(SerialiserType &ser, VkQueue queue,
                                                const VkPresentInfoKHR *pPresentInfo)
{
  SERIALISE_ELEMENT(queue);
  SERIALISE_ELEMENT_LOCAL(PresentInfo, *pPresentInfo).Important();

  ResourceId PresentedImage;

  if(ser.IsWriting())
  {
    // use the image from the active window, or the first valid image if we don't find an active
    // window
    for(uint32_t i = 0; i < pPresentInfo->swapchainCount; i++)
    {
      VkResourceRecord *swaprecord = GetRecord(pPresentInfo->pSwapchains[i]);

      SwapchainInfo &swapInfo = *swaprecord->swapInfo;

      DeviceOwnedWindow devWnd(LayerDisp(m_Instance), swapInfo.wndHandle);

      const bool activeWindow = RenderDoc::Inst().IsActiveWindow(devWnd);

      if(activeWindow || PresentedImage == ResourceId())
        PresentedImage = GetResID(swapInfo.images[pPresentInfo->pImageIndices[i]].userSwapImage);

      if(activeWindow)
        break;
    }
  }

  // we don't have all the information we need about swapchains on replay to get the presented image
  // just from the PresentInfo struct, so we hide it away here
  SERIALISE_ELEMENT(PresentedImage).Hidden();

  Serialise_DebugMessages(ser);

  SERIALISE_CHECK_READ_ERRORS();

  if(IsReplayingAndReading() && IsLoading(m_State))
  {
    AddEvent();

    ActionDescription action;

    action.customName = StringFormat::Fmt("vkQueuePresentKHR(%s)", ToStr(PresentedImage).c_str());
    action.flags |= ActionFlags::Present;

    m_LastPresentedImage = action.copyDestination = PresentedImage;

    AddAction(action);
  }

  return true;
}

VkResult WrappedVulkan::vkQueuePresentKHR(VkQueue queue, const VkPresentInfoKHR *pPresentInfo)
{
  AdvanceFrame();

  if(Vulkan_Debug_VerboseCommandRecording())
  {
    RDCLOG("vkQueuePresentKHR() to queue %s", ToStr(GetResID(queue)).c_str());
  }

  rdcarray<VkSwapchainKHR> unwrappedSwaps;
  rdcarray<VkSemaphore> unwrappedWaitSems;

  VkPresentInfoKHR unwrappedInfo = *pPresentInfo;

  for(uint32_t i = 0; i < unwrappedInfo.swapchainCount; i++)
    unwrappedSwaps.push_back(Unwrap(unwrappedInfo.pSwapchains[i]));
  for(uint32_t i = 0; i < unwrappedInfo.waitSemaphoreCount; i++)
    unwrappedWaitSems.push_back(Unwrap(unwrappedInfo.pWaitSemaphores[i]));

  unwrappedInfo.pSwapchains = unwrappedSwaps.data();

  const VkBaseInStructure *next = (const VkBaseInStructure *)pPresentInfo->pNext;
  while(next)
  {
    // allowed (and ignored) pNext structs
    if(next->sType != VK_STRUCTURE_TYPE_DISPLAY_PRESENT_INFO_KHR &&
       next->sType != VK_STRUCTURE_TYPE_DEVICE_GROUP_PRESENT_INFO_KHR &&
       next->sType != VK_STRUCTURE_TYPE_PRESENT_REGIONS_KHR &&
       next->sType != VK_STRUCTURE_TYPE_PRESENT_TIMES_INFO_GOOGLE &&
       next->sType != VK_STRUCTURE_TYPE_PRESENT_ID_KHR &&
       next->sType != VK_STRUCTURE_TYPE_PRESENT_ID_2_KHR &&
       next->sType != VK_STRUCTURE_TYPE_SWAPCHAIN_PRESENT_FENCE_INFO_KHR &&
       next->sType != VK_STRUCTURE_TYPE_SWAPCHAIN_PRESENT_MODE_INFO_KHR)
    {
      RDCWARN("Unsupported pNext structure in pPresentInfo: %s", ToStr(next->sType).c_str());
    }

    next = next->pNext;
  }

  if(IsBackgroundCapturing(m_State))
    GetResourceManager()->CleanBackgroundFrameReferences();

  m_LastSwap = ResourceId();

  byte *tempMem = GetTempMemory(GetNextPatchSize(pPresentInfo->pNext));

  if(pPresentInfo->swapchainCount == 1)
  {
    VkPresentInfoKHR mutableInfo = *pPresentInfo;

    byte *mem = tempMem;
    UnwrapNextChain(m_State, "VkPresentInfoKHR", mem, (VkBaseInStructure *)&mutableInfo);

    HandlePresent(queue, &mutableInfo, unwrappedWaitSems);
  }
  else
  {
    VkPresentInfoKHR mutableInfo = *pPresentInfo;

    byte *mem = tempMem;
    UnwrapNextChain(m_State, "VkPresentInfoKHR", mem, (VkBaseInStructure *)&mutableInfo);

    mutableInfo.swapchainCount = 1;

    VkDeviceGroupPresentInfoKHR *groups = (VkDeviceGroupPresentInfoKHR *)FindNextStruct(
        &mutableInfo, VK_STRUCTURE_TYPE_DEVICE_GROUP_PRESENT_INFO_KHR);
    if(groups)
      groups->swapchainCount = 1;

    VkPresentRegionsKHR *regions =
        (VkPresentRegionsKHR *)FindNextStruct(&mutableInfo, VK_STRUCTURE_TYPE_PRESENT_REGIONS_KHR);
    if(regions)
      regions->swapchainCount = 1;

    VkPresentTimesInfoGOOGLE *times = (VkPresentTimesInfoGOOGLE *)FindNextStruct(
        &mutableInfo, VK_STRUCTURE_TYPE_PRESENT_TIMES_INFO_GOOGLE);
    if(times)
      times->swapchainCount = 1;

    VkPresentIdKHR *ids =
        (VkPresentIdKHR *)FindNextStruct(&mutableInfo, VK_STRUCTURE_TYPE_PRESENT_ID_KHR);
    if(ids)
      ids->swapchainCount = 1;

    VkPresentId2KHR *ids2 =
        (VkPresentId2KHR *)FindNextStruct(&mutableInfo, VK_STRUCTURE_TYPE_PRESENT_ID_2_KHR);
    if(ids2)
      ids2->swapchainCount = 1;

    VkSwapchainPresentFenceInfoKHR *fences = (VkSwapchainPresentFenceInfoKHR *)FindNextStruct(
        &mutableInfo, VK_STRUCTURE_TYPE_SWAPCHAIN_PRESENT_FENCE_INFO_KHR);
    if(fences)
      fences->swapchainCount = 1;

    VkSwapchainPresentModeInfoKHR *mode = (VkSwapchainPresentModeInfoKHR *)FindNextStruct(
        &mutableInfo, VK_STRUCTURE_TYPE_SWAPCHAIN_PRESENT_FENCE_INFO_KHR);
    if(mode)
      mode->swapchainCount = 1;

    for(uint32_t i = 0; i < pPresentInfo->swapchainCount; i++)
    {
      HandlePresent(queue, &mutableInfo, unwrappedWaitSems);

      mutableInfo.pSwapchains++;
      mutableInfo.pImageIndices++;
      mutableInfo.pResults++;
      if(groups)
        groups->pDeviceMasks++;
      if(regions)
        regions->pRegions++;
      if(ids)
        ids->pPresentIds++;
      if(ids2)
        ids2->pPresentIds++;
      if(times)
        times->pTimes++;
      if(fences)
        fences->pFences++;
      if(mode)
        mode->pPresentModes++;
    }
  }

  unwrappedInfo.pWaitSemaphores = unwrappedWaitSems.data();
  unwrappedInfo.waitSemaphoreCount = (uint32_t)unwrappedWaitSems.size();

  UnwrapNextChain(m_State, "VkPresentInfoKHR", tempMem, (VkBaseInStructure *)&unwrappedInfo);

  VkResult vkr;
  SERIALISE_TIME_CALL(vkr = ObjDisp(queue)->QueuePresentKHR(Unwrap(queue), &unwrappedInfo));

  if(IsActiveCapturing(m_State))
  {
    CACHE_THREAD_SERIALISER();

    SCOPED_SERIALISE_CHUNK(VulkanChunk::vkQueuePresentKHR);
    Serialise_vkQueuePresentKHR(ser, queue, pPresentInfo);

    GetResourceManager()->MarkResourceFrameReferenced(GetResID(queue), eFrameRef_Read);

    m_FrameCaptureRecord->AddChunk(scope.Get());
  }

  // do Present handling all the way after serialisation, so the present call is included in the
  // captured frame.

  for(uint32_t i = 0; i < pPresentInfo->swapchainCount; i++)
  {
    VkSwapchainKHR swap = pPresentInfo->pSwapchains[i];

    VkResourceRecord *swaprecord = GetRecord(swap);
    RDCASSERT(swaprecord->swapInfo);

    SwapchainInfo &swapInfo = *swaprecord->swapInfo;

    Present(DeviceOwnedWindow(LayerDisp(m_Instance), swapInfo.wndHandle));
  }

  return vkr;
}

void WrappedVulkan::HandlePresent(VkQueue queue, const VkPresentInfoKHR *pPresentInfo,
                                  rdcarray<VkSemaphore> &unwrappedWaitSems)
{
  SCOPED_LOCK(m_PresentLock);

  // any array is exploded above in vkQueuePresentKHR, so just look at the first element
  VkSwapchainKHR swap = pPresentInfo->pSwapchains[0];
  uint32_t imgIndex = pPresentInfo->pImageIndices[0];

  VkResourceRecord *swaprecord = GetRecord(swap);
  RDCASSERT(swaprecord->swapInfo);

  SwapchainInfo &swapInfo = *swaprecord->swapInfo;

  DeviceOwnedWindow devWnd(LayerDisp(m_Instance), swapInfo.wndHandle);

  if(IsActiveCapturing(m_State))
  {
    swapInfo.lastImage = swapInfo.images[imgIndex].userSwapImage;
    VkImageLayout backbufferExpectedLayout =
        swapInfo.shared ? VK_IMAGE_LAYOUT_SHARED_PRESENT_KHR : VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

    // we're using the fake image it is in layout general not present
    if(ForceBDA())
      backbufferExpectedLayout = VK_IMAGE_LAYOUT_GENERAL;

    swapInfo.lastThumb = SaveThumbnail(swapInfo.lastImage, swapInfo.imageInfo,
                                       GetRecord(queue)->queueFamilyIndex, backbufferExpectedLayout);
  }
  else
  {
    swapInfo.lastThumb = RenderDoc::FramePixels();
  }

  if(m_LastSwap == ResourceId())
    m_LastSwap = swaprecord->GetResourceID();

  if(IsBackgroundCapturing(m_State))
  {
    uint32_t overlay = RenderDoc::Inst().GetOverlayBits();

    const bool fakeBackbuffers = ForceBDA();

    if(fakeBackbuffers || (overlay & eRENDERDOC_Overlay_Enabled))
    {
      VkRenderPass rp = swapInfo.rp;
      VkImage unwrappedRealSwapImage = swapInfo.images[imgIndex].unwrappedRealSwapImage;
      VkImage userSwapImage = swapInfo.images[imgIndex].userSwapImage;
      VkFramebuffer fb = swapInfo.images[imgIndex].fb;
      VkCommandBuffer cmd = swapInfo.images[imgIndex].cmd;
      VkFence imfence = swapInfo.images[imgIndex].fence;
      VkSemaphore sem = swapInfo.images[imgIndex].overlaydone;

      VkResourceRecord *queueRecord = GetRecord(queue);
      uint32_t swapQueueIndex = queueRecord->queueFamilyIndex;

      VkDevDispatchTable *vt = ObjDisp(GetDev());

      TextPrintState textstate = {
          cmd,
          rp,
          fb,
          RDCMAX(1U, swapInfo.imageInfo.extent.width),
          RDCMAX(1U, swapInfo.imageInfo.extent.height),
          swapInfo.imageInfo.format,
      };

      // wait for this command buffer to be free
      // If this ring has never been used the fence is signalled on creation.
      // this should generally be a no-op because we only get here when we've acquired the image
      VkResult vkr = vt->WaitForFences(Unwrap(m_Device), 1, UnwrapPtr(imfence), VK_TRUE, 50000000);
      CHECK_VKR(this, vkr);

      vkr = vt->ResetFences(Unwrap(m_Device), 1, UnwrapPtr(imfence));

      ObjDisp(cmd)->ResetCommandBuffer(Unwrap(cmd), 0);

      VkCommandBufferBeginInfo beginInfo = {VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO, NULL,
                                            VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT};

      vkr = vt->BeginCommandBuffer(Unwrap(cmd), &beginInfo);
      CHECK_VKR(this, vkr);

      VkImageLayout presentLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

      if(swapInfo.shared)
        presentLayout = VK_IMAGE_LAYOUT_SHARED_PRESENT_KHR;

      VkImageMemoryBarrier bbBarrier = {
          VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
          NULL,
          0,
          0,
          presentLayout,
          VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
          swapQueueIndex,
          m_QueueFamilyIdx,
          Unwrap(userSwapImage),
          {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1},
      };

      if(swapInfo.concurrent)
        bbBarrier.srcQueueFamilyIndex = bbBarrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;

      bbBarrier.srcAccessMask = VK_ACCESS_ALL_READ_BITS | VK_ACCESS_ALL_WRITE_BITS;

      // if using descriptor buffers, we barrier both images - real and fake backbuffer to be ready
      // to copy from fake to real
      if(fakeBackbuffers)
      {
        bbBarrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;

        // we fully overwrite with a copy, so we can transition from undefined
        bbBarrier.image = unwrappedRealSwapImage;
        bbBarrier.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        bbBarrier.newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;

        DoPipelineBarrier(cmd, 1, &bbBarrier);

        bbBarrier.dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT;

        bbBarrier.image = Unwrap(userSwapImage);
        bbBarrier.oldLayout = VK_IMAGE_LAYOUT_GENERAL;
        bbBarrier.newLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
        DoPipelineBarrier(cmd, 1, &bbBarrier);
      }
      else
      {
        bbBarrier.dstAccessMask =
            VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT;

        DoPipelineBarrier(cmd, 1, &bbBarrier);
      }

      rdcarray<VkPipelineStageFlags> waitStage;
      waitStage.fill(unwrappedWaitSems.size(), VK_PIPELINE_STAGE_ALL_COMMANDS_BIT);

      uint32_t ringIdx = 0;

      VkSubmitInfo submitInfo = {VK_STRUCTURE_TYPE_SUBMIT_INFO};

      // wait on the present's semaphores
      submitInfo.pWaitDstStageMask = waitStage.data();
      submitInfo.pWaitSemaphores = unwrappedWaitSems.data();
      submitInfo.waitSemaphoreCount = (uint32_t)unwrappedWaitSems.size();

      // and signal overlaydone
      submitInfo.pSignalSemaphores = UnwrapPtr(sem);
      submitInfo.signalSemaphoreCount = 1;

      if(swapQueueIndex != m_QueueFamilyIdx && !swapInfo.concurrent)
      {
        ringIdx = m_ExternalQueues[swapQueueIndex].GetNextIdx();

        VkCommandBuffer extQCmd = m_ExternalQueues[swapQueueIndex].ring[ringIdx].acquire;
        VkFence fence = m_ExternalQueues[swapQueueIndex].ring[ringIdx].fence;

        // wait for this queue ring to be free, but with a reasonably aggressive timeout (50ms). If
        // this ring has never been used the fence is signalled on creation
        vkr = vt->WaitForFences(Unwrap(m_Device), 1, UnwrapPtr(fence), VK_TRUE, 50000000);
        CHECK_VKR(this, vkr);

        vkr = vt->ResetFences(Unwrap(m_Device), 1, UnwrapPtr(fence));

        vkr = vt->BeginCommandBuffer(Unwrap(extQCmd), &beginInfo);
        CHECK_VKR(this, vkr);

        // if using fake backbuffers, we barrier both images - real and fake backbuffer
        if(fakeBackbuffers)
        {
          bbBarrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;

          bbBarrier.image = unwrappedRealSwapImage;
          bbBarrier.oldLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
          bbBarrier.newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;

          DoPipelineBarrier(extQCmd, 1, &bbBarrier);

          bbBarrier.dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT;

          bbBarrier.image = Unwrap(userSwapImage);
          bbBarrier.oldLayout = VK_IMAGE_LAYOUT_GENERAL;
          bbBarrier.newLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
          DoPipelineBarrier(extQCmd, 1, &bbBarrier);
        }
        else
        {
          DoPipelineBarrier(extQCmd, 1, &bbBarrier);
        }

        ObjDisp(extQCmd)->EndCommandBuffer(Unwrap(extQCmd));

        VkQueue q = m_ExternalQueues[swapQueueIndex].queue;

        // wait on present semaphores as before, but on the proper (external) queue.

        // submit the acquire command buffer (release from the external point of view)
        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = UnwrapPtr(extQCmd);

        // signal the semaphore that we'll wait on for our overlay command buffer
        submitInfo.signalSemaphoreCount = 1;
        submitInfo.pSignalSemaphores =
            UnwrapPtr(m_ExternalQueues[swapQueueIndex].ring[ringIdx].fromext);

        vkr = ObjDisp(q)->QueueSubmit(Unwrap(q), 1, &submitInfo, VK_NULL_HANDLE);
        CHECK_VKR(this, vkr);

        // next submit needs to wait on fromext
        unwrappedWaitSems.assign(submitInfo.pSignalSemaphores, 1);
        waitStage.resize(1);

        submitInfo.pWaitDstStageMask = waitStage.data();
        submitInfo.pWaitSemaphores = unwrappedWaitSems.data();
        submitInfo.waitSemaphoreCount = (uint32_t)unwrappedWaitSems.size();

        // and signal toext
        submitInfo.pSignalSemaphores =
            UnwrapPtr(m_ExternalQueues[swapQueueIndex].ring[ringIdx].toext);
      }

      rdcstr overlayText =
          RenderDoc::Inst().GetOverlayText(RDCDriver::Vulkan, devWnd, m_FrameCounter, 0);

      if(m_LastCaptureFailed > 0 && Timing::GetUnixTimestamp() - m_LastCaptureFailed < 5)
        overlayText += StringFormat::Fmt("\nCapture failed: %s",
                                         ResultDetails(m_LastCaptureError).Message().c_str());

      if(fakeBackbuffers)
      {
        VkImageCopy region = {};
        region.dstSubresource.aspectMask = region.srcSubresource.aspectMask =
            VK_IMAGE_ASPECT_COLOR_BIT;
        region.dstSubresource.layerCount = region.srcSubresource.layerCount = 1;
        region.extent = swapInfo.imageInfo.extent;
        ObjDisp(cmd)->CmdCopyImage(Unwrap(cmd), Unwrap(userSwapImage),
                                   VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, unwrappedRealSwapImage,
                                   VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);

        VkImageMemoryBarrier tmpBarrier = bbBarrier;
        // remove any queue family transfer
        tmpBarrier.srcQueueFamilyIndex = tmpBarrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;

        // now do what the barrier above would have done, put the real swapchain in color attachment ready to render to
        tmpBarrier.image = unwrappedRealSwapImage;
        tmpBarrier.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
        tmpBarrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
        tmpBarrier.newLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        tmpBarrier.dstAccessMask =
            VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT;
        DoPipelineBarrier(cmd, 1, &tmpBarrier);
      }

      if(!overlayText.empty() && (overlay & eRENDERDOC_Overlay_Enabled))
      {
        m_TextRenderer->BeginText(textstate);

        m_TextRenderer->RenderText(textstate, 0.0f, 0.0f, overlayText);

        m_TextRenderer->EndText(textstate);
      }

      std::swap(bbBarrier.srcQueueFamilyIndex, bbBarrier.dstQueueFamilyIndex);
      std::swap(bbBarrier.oldLayout, bbBarrier.newLayout);
      bbBarrier.dstAccessMask = VK_ACCESS_ALL_READ_BITS;

      if(fakeBackbuffers)
      {
        bbBarrier.srcAccessMask =
            VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT;

        bbBarrier.image = unwrappedRealSwapImage;
        bbBarrier.oldLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        bbBarrier.newLayout = presentLayout;

        DoPipelineBarrier(textstate.cmd, 1, &bbBarrier);

        bbBarrier.srcAccessMask = VK_ACCESS_TRANSFER_READ_BIT;

        bbBarrier.image = Unwrap(userSwapImage);
        bbBarrier.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
        bbBarrier.newLayout = VK_IMAGE_LAYOUT_GENERAL;
        DoPipelineBarrier(textstate.cmd, 1, &bbBarrier);
      }
      else
      {
        bbBarrier.srcAccessMask =
            VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT;

        DoPipelineBarrier(textstate.cmd, 1, &bbBarrier);
      }

      ObjDisp(cmd)->EndCommandBuffer(Unwrap(cmd));

      // use the queue given, if possible, since we know it's safe from threading issues
      VkQueue normalQueue = queue;

      // however we do need to submit our render command buffer on the right family index.
      // this is not necessarily safe - m_Queue is stolen from the application and may be in use
      // elsewhere, but that would require both presenting off-queue as well as another thread
      // racing to use this queue
      if(swapQueueIndex != m_QueueFamilyIdx)
        normalQueue = m_Queue;

      {
        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = UnwrapPtr(cmd);

        vkr = ObjDisp(normalQueue)->QueueSubmit(Unwrap(normalQueue), 1, &submitInfo, Unwrap(imfence));
        CHECK_VKR(this, vkr);
      }

      if(swapQueueIndex != m_QueueFamilyIdx && !swapInfo.concurrent)
      {
        VkCommandBuffer extQCmd = m_ExternalQueues[swapQueueIndex].ring[ringIdx].release;
        VkFence fence = m_ExternalQueues[swapQueueIndex].ring[ringIdx].fence;

        vkr = vt->BeginCommandBuffer(Unwrap(extQCmd), &beginInfo);
        CHECK_VKR(this, vkr);

        if(fakeBackbuffers)
        {
          bbBarrier.srcAccessMask =
              VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT;

          bbBarrier.image = unwrappedRealSwapImage;
          bbBarrier.oldLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
          bbBarrier.newLayout = presentLayout;

          DoPipelineBarrier(extQCmd, 1, &bbBarrier);

          bbBarrier.srcAccessMask = VK_ACCESS_TRANSFER_READ_BIT;

          bbBarrier.image = Unwrap(userSwapImage);
          bbBarrier.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
          bbBarrier.newLayout = VK_IMAGE_LAYOUT_GENERAL;
          DoPipelineBarrier(extQCmd, 1, &bbBarrier);
        }
        else
        {
          bbBarrier.srcAccessMask =
              VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT;

          DoPipelineBarrier(extQCmd, 1, &bbBarrier);
        }

        ObjDisp(extQCmd)->EndCommandBuffer(Unwrap(extQCmd));

        VkQueue q = m_ExternalQueues[swapQueueIndex].queue;

        // wait on toext which was signalled above
        unwrappedWaitSems.assign(submitInfo.pSignalSemaphores, 1);
        waitStage.resize(1);

        submitInfo.pWaitDstStageMask = waitStage.data();
        submitInfo.pWaitSemaphores = unwrappedWaitSems.data();
        submitInfo.waitSemaphoreCount = (uint32_t)unwrappedWaitSems.size();

        // release to the external queue
        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = UnwrapPtr(extQCmd);

        // signal the overlaydone semaphore
        submitInfo.signalSemaphoreCount = 1;
        submitInfo.pSignalSemaphores = UnwrapPtr(sem);

        // submit and signal the fence when we're done, so we know next time around that this is
        // safe to re-use
        vkr = ObjDisp(q)->QueueSubmit(Unwrap(q), 1, &submitInfo, Unwrap(fence));
        CHECK_VKR(this, vkr);
      }

      // the next thing waits on our new semaphore - whether a subsequent overlay render or the
      // present
      unwrappedWaitSems = {submitInfo.pSignalSemaphores[0]};
    }
  }
}

// creation functions are in vk_<platform>.cpp

void WrappedVulkan::vkDestroySurfaceKHR(VkInstance instance, VkSurfaceKHR surface,
                                        const VkAllocationCallbacks *)
{
  if(surface == VK_NULL_HANDLE)
    return;

  WrappedVkSurfaceKHR *wrapper = GetWrapped(surface);

  // record pointer has window handle packed in
  if(wrapper->record)
  {
    PackedWindowHandle *wnd = (PackedWindowHandle *)wrapper->record;
    Keyboard::RemoveInputWindow(wnd->system, wnd->handle);

    RenderDoc::Inst().RemoveFrameCapturer(DeviceOwnedWindow(LayerDisp(m_Instance), wnd->handle));

    delete wnd;
  }

  // now set record pointer back to NULL so no-one tries to delete it
  wrapper->record = NULL;

  VkSurfaceKHR unwrappedObj = wrapper->real.As<VkSurfaceKHR>();

  GetResourceManager()->ReleaseWrappedResource(surface, true);
  ObjDisp(instance)->DestroySurfaceKHR(Unwrap(instance), unwrappedObj, NULL);
}

// VK_KHR_display and VK_KHR_display_swapchain. These have no library or include dependencies so
// wecan just compile them in on all platforms to reduce platform-specific code. They are mostly
// only actually used though on *nix.

VkResult WrappedVulkan::vkGetPhysicalDeviceDisplayPropertiesKHR(VkPhysicalDevice physicalDevice,
                                                                uint32_t *pPropertyCount,
                                                                VkDisplayPropertiesKHR *pProperties)
{
  return ObjDisp(physicalDevice)
      ->GetPhysicalDeviceDisplayPropertiesKHR(Unwrap(physicalDevice), pPropertyCount, pProperties);
}

VkResult WrappedVulkan::vkGetPhysicalDeviceDisplayPlanePropertiesKHR(
    VkPhysicalDevice physicalDevice, uint32_t *pPropertyCount,
    VkDisplayPlanePropertiesKHR *pProperties)
{
  return ObjDisp(physicalDevice)
      ->GetPhysicalDeviceDisplayPlanePropertiesKHR(Unwrap(physicalDevice), pPropertyCount,
                                                   pProperties);
}

VkResult WrappedVulkan::vkGetDisplayPlaneSupportedDisplaysKHR(VkPhysicalDevice physicalDevice,
                                                              uint32_t planeIndex,
                                                              uint32_t *pDisplayCount,
                                                              VkDisplayKHR *pDisplays)
{
  // we don't wrap the resulting displays since there's no data we need for them
  return ObjDisp(physicalDevice)
      ->GetDisplayPlaneSupportedDisplaysKHR(Unwrap(physicalDevice), planeIndex, pDisplayCount,
                                            pDisplays);
}

VkResult WrappedVulkan::vkGetDisplayModePropertiesKHR(VkPhysicalDevice physicalDevice,
                                                      VkDisplayKHR display, uint32_t *pPropertyCount,
                                                      VkDisplayModePropertiesKHR *pProperties)
{
  // display is not wrapped since we have no need of any data associated with it
  return ObjDisp(physicalDevice)
      ->GetDisplayModePropertiesKHR(Unwrap(physicalDevice), display, pPropertyCount, pProperties);
}

VkResult WrappedVulkan::vkCreateDisplayModeKHR(VkPhysicalDevice physicalDevice, VkDisplayKHR display,
                                               const VkDisplayModeCreateInfoKHR *pCreateInfo,
                                               const VkAllocationCallbacks *, VkDisplayModeKHR *pMode)
{
  // we don't wrap the resulting mode since there's no data we need for it
  return ObjDisp(physicalDevice)
      ->CreateDisplayModeKHR(Unwrap(physicalDevice), display, pCreateInfo, NULL, pMode);
}

VkResult WrappedVulkan::vkGetDisplayPlaneCapabilitiesKHR(VkPhysicalDevice physicalDevice,
                                                         VkDisplayModeKHR mode, uint32_t planeIndex,
                                                         VkDisplayPlaneCapabilitiesKHR *pCapabilities)
{
  // mode is not wrapped since we have no need of any data associated with it
  return ObjDisp(physicalDevice)
      ->GetDisplayPlaneCapabilitiesKHR(Unwrap(physicalDevice), mode, planeIndex, pCapabilities);
}

VkResult WrappedVulkan::vkCreateDisplayPlaneSurfaceKHR(VkInstance instance,
                                                       const VkDisplaySurfaceCreateInfoKHR *pCreateInfo,
                                                       const VkAllocationCallbacks *,
                                                       VkSurfaceKHR *pSurface)
{
  // should not come in here at all on replay
  RDCASSERT(IsCaptureMode(m_State));

  VkResult ret =
      ObjDisp(instance)->CreateDisplayPlaneSurfaceKHR(Unwrap(instance), pCreateInfo, NULL, pSurface);

  if(ret == VK_SUCCESS)
  {
    // we must wrap surfaces to be consistent with the rest of the code and surface handling,
    // but there's nothing actually to do here - no meaningful data we care about here.
    GetResourceManager()->WrapResource(ResourceId(), Unwrap(instance), *pSurface);

    WrappedVkSurfaceKHR *wrapped = GetWrapped(*pSurface);

    // we don't have an actual OS handle to identify this window. Instead construct something
    // that should be unique and hopefully not clashing/overlapping with other window handles
    // in use.
    uintptr_t fakeWindowHandle;
    fakeWindowHandle = (uintptr_t)NON_DISP_TO_UINT64(pCreateInfo->displayMode);
    fakeWindowHandle += pCreateInfo->planeIndex;
    fakeWindowHandle += pCreateInfo->planeStackIndex << 4;

    wrapped->record = RegisterSurface(WindowingSystem::Headless, (void *)fakeWindowHandle);
  }

  return ret;
}

VkResult WrappedVulkan::vkCreateSharedSwapchainsKHR(VkDevice device, uint32_t swapchainCount,
                                                    const VkSwapchainCreateInfoKHR *pCreateInfos,
                                                    const VkAllocationCallbacks *,
                                                    VkSwapchainKHR *pSwapchains)
{
  VkSwapchainCreateInfoKHR *unwrapped = GetTempArray<VkSwapchainCreateInfoKHR>(swapchainCount);
  for(uint32_t i = 0; i < swapchainCount; i++)
  {
    unwrapped[i] = pCreateInfos[i];
    // make sure we can readback to get the screenshot, and render to it for the text overlay
    unwrapped[i].imageUsage |= VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    unwrapped[i].surface = Unwrap(unwrapped[i].surface);
    unwrapped[i].oldSwapchain = Unwrap(unwrapped[i].oldSwapchain);
  }

  VkResult ret = ObjDisp(device)->CreateSharedSwapchainsKHR(Unwrap(device), swapchainCount,
                                                            unwrapped, NULL, pSwapchains);

  if(ret == VK_SUCCESS)
  {
    for(uint32_t i = 0; i < swapchainCount; i++)
      WrapAndProcessCreatedSwapchain(device, pCreateInfos + i, pSwapchains + i);
  }

  return ret;
}

VkResult WrappedVulkan::vkReleaseDisplayEXT(VkPhysicalDevice physicalDevice, VkDisplayKHR display)
{
  // displays are not wrapped
  return ObjDisp(physicalDevice)->ReleaseDisplayEXT(Unwrap(physicalDevice), display);
}

VkResult WrappedVulkan::vkAcquireDrmDisplayEXT(VkPhysicalDevice physicalDevice, int32_t drmFd,
                                               VkDisplayKHR display)
{
  return ObjDisp(physicalDevice)->AcquireDrmDisplayEXT(Unwrap(physicalDevice), drmFd, display);
}

VkResult WrappedVulkan::vkGetDrmDisplayEXT(VkPhysicalDevice physicalDevice, int32_t drmFd,
                                           uint32_t connectorId, VkDisplayKHR *display)
{
  // displays are not wrapped
  return ObjDisp(physicalDevice)->GetDrmDisplayEXT(Unwrap(physicalDevice), drmFd, connectorId, display);
}

VkResult WrappedVulkan::vkGetDeviceGroupPresentCapabilitiesKHR(
    VkDevice device, VkDeviceGroupPresentCapabilitiesKHR *pDeviceGroupPresentCapabilities)
{
  return ObjDisp(device)->GetDeviceGroupPresentCapabilitiesKHR(Unwrap(device),
                                                               pDeviceGroupPresentCapabilities);
}

VkResult WrappedVulkan::vkGetDeviceGroupSurfacePresentModesKHR(VkDevice device, VkSurfaceKHR surface,
                                                               VkDeviceGroupPresentModeFlagsKHR *pModes)
{
  return ObjDisp(device)->GetDeviceGroupSurfacePresentModesKHR(Unwrap(device), Unwrap(surface),
                                                               pModes);
}

VkResult WrappedVulkan::vkGetPhysicalDevicePresentRectanglesKHR(VkPhysicalDevice physicalDevice,
                                                                VkSurfaceKHR surface,
                                                                uint32_t *pRectCount,
                                                                VkRect2D *pRects)
{
  return ObjDisp(physicalDevice)
      ->GetPhysicalDevicePresentRectanglesKHR(Unwrap(physicalDevice), Unwrap(surface), pRectCount,
                                              pRects);
}

VkResult WrappedVulkan::vkAcquireNextImage2KHR(VkDevice device,
                                               const VkAcquireNextImageInfoKHR *pAcquireInfo,
                                               uint32_t *pImageIndex)
{
  VkAcquireNextImageInfoKHR unwrapped = *pAcquireInfo;
  unwrapped.semaphore = Unwrap(unwrapped.semaphore);
  unwrapped.fence = Unwrap(unwrapped.fence);
  unwrapped.swapchain = Unwrap(unwrapped.swapchain);

  return ObjDisp(device)->AcquireNextImage2KHR(Unwrap(device), &unwrapped, pImageIndex);
}

VkResult WrappedVulkan::vkGetPhysicalDeviceSurfaceCapabilities2KHR(
    VkPhysicalDevice physicalDevice, const VkPhysicalDeviceSurfaceInfo2KHR *pSurfaceInfo,
    VkSurfaceCapabilities2KHR *pSurfaceCapabilities)
{
  VkPhysicalDeviceSurfaceInfo2KHR unwrapped = *pSurfaceInfo;
  unwrapped.surface = Unwrap(unwrapped.surface);

  return ObjDisp(physicalDevice)
      ->GetPhysicalDeviceSurfaceCapabilities2KHR(Unwrap(physicalDevice), &unwrapped,
                                                 pSurfaceCapabilities);
}

VkResult WrappedVulkan::vkGetPhysicalDeviceSurfaceFormats2KHR(
    VkPhysicalDevice physicalDevice, const VkPhysicalDeviceSurfaceInfo2KHR *pSurfaceInfo,
    uint32_t *pSurfaceFormatCount, VkSurfaceFormat2KHR *pSurfaceFormats)
{
  VkPhysicalDeviceSurfaceInfo2KHR unwrapped = *pSurfaceInfo;
  unwrapped.surface = Unwrap(unwrapped.surface);

  return ObjDisp(physicalDevice)
      ->GetPhysicalDeviceSurfaceFormats2KHR(Unwrap(physicalDevice), &unwrapped, pSurfaceFormatCount,
                                            pSurfaceFormats);
}

VkResult WrappedVulkan::vkGetPhysicalDeviceDisplayProperties2KHR(VkPhysicalDevice physicalDevice,
                                                                 uint32_t *pPropertyCount,
                                                                 VkDisplayProperties2KHR *pProperties)
{
  return ObjDisp(physicalDevice)
      ->GetPhysicalDeviceDisplayProperties2KHR(Unwrap(physicalDevice), pPropertyCount, pProperties);
}

VkResult WrappedVulkan::vkGetPhysicalDeviceDisplayPlaneProperties2KHR(
    VkPhysicalDevice physicalDevice, uint32_t *pPropertyCount,
    VkDisplayPlaneProperties2KHR *pProperties)
{
  return ObjDisp(physicalDevice)
      ->GetPhysicalDeviceDisplayPlaneProperties2KHR(Unwrap(physicalDevice), pPropertyCount,
                                                    pProperties);
}

VkResult WrappedVulkan::vkGetDisplayModeProperties2KHR(VkPhysicalDevice physicalDevice,
                                                       VkDisplayKHR display, uint32_t *pPropertyCount,
                                                       VkDisplayModeProperties2KHR *pProperties)
{
  // displays are not wrapped
  return ObjDisp(physicalDevice)
      ->GetDisplayModeProperties2KHR(Unwrap(physicalDevice), display, pPropertyCount, pProperties);
}

VkResult WrappedVulkan::vkGetDisplayPlaneCapabilities2KHR(
    VkPhysicalDevice physicalDevice, const VkDisplayPlaneInfo2KHR *pDisplayPlaneInfo,
    VkDisplayPlaneCapabilities2KHR *pCapabilities)
{
  return ObjDisp(physicalDevice)
      ->GetDisplayPlaneCapabilities2KHR(Unwrap(physicalDevice), pDisplayPlaneInfo, pCapabilities);
}

VkResult WrappedVulkan::vkGetSwapchainStatusKHR(VkDevice device, VkSwapchainKHR swapchain)
{
  return ObjDisp(device)->GetSwapchainStatusKHR(Unwrap(device), Unwrap(swapchain));
}

VkResult WrappedVulkan::vkCreateHeadlessSurfaceEXT(VkInstance instance,
                                                   const VkHeadlessSurfaceCreateInfoEXT *pCreateInfo,
                                                   const VkAllocationCallbacks *,
                                                   VkSurfaceKHR *pSurface)
{
  // should not come in here at all on replay
  RDCASSERT(IsCaptureMode(m_State));

  VkResult ret =
      ObjDisp(instance)->CreateHeadlessSurfaceEXT(Unwrap(instance), pCreateInfo, NULL, pSurface);

  if(ret == VK_SUCCESS)
  {
    // we must wrap surfaces to be consistent with the rest of the code and surface handling,
    // but there's nothing actually to do here - no meaningful data we care about here.
    GetResourceManager()->WrapResource(ResourceId(), Unwrap(instance), *pSurface);

    WrappedVkSurfaceKHR *wrapped = GetWrapped(*pSurface);

    // we don't have an actual OS handle to identify this window. Instead construct something
    // that should be unique and hopefully not clashing/overlapping with other window handles
    // in use.
    uintptr_t fakeWindowHandle = (uintptr_t)wrapped->real.handle;

    wrapped->record = RegisterSurface(WindowingSystem::Headless, (void *)fakeWindowHandle);
  }

  return ret;
}

VkResult WrappedVulkan::vkWaitForPresentKHR(VkDevice device, VkSwapchainKHR swapchain,
                                            uint64_t presentId, uint64_t timeout)
{
  return ObjDisp(device)->WaitForPresentKHR(Unwrap(device), Unwrap(swapchain), presentId, timeout);
}

VkResult WrappedVulkan::vkWaitForPresent2KHR(VkDevice device, VkSwapchainKHR swapchain,
                                             const VkPresentWait2InfoKHR *pPresentWait2Info)
{
  return ObjDisp(device)->WaitForPresent2KHR(Unwrap(device), Unwrap(swapchain), pPresentWait2Info);
}

VkResult WrappedVulkan::vkReleaseSwapchainImagesKHR(VkDevice device,
                                                    const VkReleaseSwapchainImagesInfoKHR *pReleaseInfo)
{
  VkReleaseSwapchainImagesInfoKHR releaseInfo = *pReleaseInfo;
  releaseInfo.swapchain = Unwrap(releaseInfo.swapchain);
  return ObjDisp(device)->ReleaseSwapchainImagesKHR(Unwrap(device), &releaseInfo);
}

// we can forward this straight on regardless, as our handling of dispatch tables means if only the
// EXT is available it will go through to the EXT from the driver, and we would rather merge the
// EXT/KHR paths and silently promote than keep them separate and maintain two paths.
VkResult WrappedVulkan::vkReleaseSwapchainImagesEXT(VkDevice device,
                                                    const VkReleaseSwapchainImagesInfoKHR *pReleaseInfo)
{
  return vkReleaseSwapchainImagesKHR(device, pReleaseInfo);
}

VkResult WrappedVulkan::vkGetPastPresentationTimingEXT(
    VkDevice device, const VkPastPresentationTimingInfoEXT *pPastPresentationTimingInfo,
    VkPastPresentationTimingPropertiesEXT *pPastPresentationTimingProperties)
{
  VkPastPresentationTimingInfoEXT timingInfo = *pPastPresentationTimingInfo;
  timingInfo.swapchain = Unwrap(timingInfo.swapchain);
  return ObjDisp(device)->GetPastPresentationTimingEXT(Unwrap(device), &timingInfo,
                                                       pPastPresentationTimingProperties);
}

VkResult WrappedVulkan::vkGetSwapchainTimeDomainPropertiesEXT(
    VkDevice device, VkSwapchainKHR swapchain,
    VkSwapchainTimeDomainPropertiesEXT *pSwapchainTimeDomainProperties, uint64_t *pTimeDomainsCounter)
{
  return ObjDisp(device)->GetSwapchainTimeDomainPropertiesEXT(
      Unwrap(device), Unwrap(swapchain), pSwapchainTimeDomainProperties, pTimeDomainsCounter);
}

VkResult WrappedVulkan::vkGetSwapchainTimingPropertiesEXT(
    VkDevice device, VkSwapchainKHR swapchain,
    VkSwapchainTimingPropertiesEXT *pSwapchainTimingProperties,
    uint64_t *pSwapchainTimingPropertiesCounter)
{
  return ObjDisp(device)->GetSwapchainTimingPropertiesEXT(Unwrap(device), Unwrap(swapchain),
                                                          pSwapchainTimingProperties,
                                                          pSwapchainTimingPropertiesCounter);
}

VkResult WrappedVulkan::vkSetSwapchainPresentTimingQueueSizeEXT(VkDevice device,
                                                                VkSwapchainKHR swapchain,
                                                                uint32_t size)
{
  return ObjDisp(device)->SetSwapchainPresentTimingQueueSizeEXT(Unwrap(device), Unwrap(swapchain),
                                                                size);
}

#ifdef VK_USE_PLATFORM_WIN32_KHR
VkResult WrappedVulkan::vkCreateWin32SurfaceKHR(VkInstance instance,
                                                const VkWin32SurfaceCreateInfoKHR *pCreateInfo,
                                                const VkAllocationCallbacks *, VkSurfaceKHR *pSurface)
{
  // should not come in here at all on replay
  RDCASSERT(IsCaptureMode(m_State));

  VkResult ret =
      ObjDisp(instance)->CreateWin32SurfaceKHR(Unwrap(instance), pCreateInfo, NULL, pSurface);

  if(ret == VK_SUCCESS)
  {
    GetResourceManager()->WrapResource(ResourceId(), Unwrap(instance), *pSurface);

    WrappedVkSurfaceKHR *wrapped = GetWrapped(*pSurface);

    // since there's no point in allocating a full resource record and storing the window
    // handle under there somewhere, we just cast. We won't use the resource record for anything
    wrapped->record = RegisterSurface(WindowingSystem::Win32, (void *)pCreateInfo->hwnd);
  }

  return ret;
}

VkBool32 WrappedVulkan::vkGetPhysicalDeviceWin32PresentationSupportKHR(VkPhysicalDevice physicalDevice,
                                                                       uint32_t queueFamilyIndex)
{
  return ObjDisp(physicalDevice)
      ->GetPhysicalDeviceWin32PresentationSupportKHR(Unwrap(physicalDevice), queueFamilyIndex);
}
#endif

INSTANTIATE_FUNCTION_SERIALISED(VkResult, vkCreateSwapchainKHR, VkDevice device,
                                const VkSwapchainCreateInfoKHR *pCreateInfo,
                                const VkAllocationCallbacks *, VkSwapchainKHR *pSwapchain);

INSTANTIATE_FUNCTION_SERIALISED(VkResult, vkGetSwapchainImagesKHR, VkDevice device,
                                VkSwapchainKHR swapchain, uint32_t *pSwapchainImageCount,
                                VkImage *pSwapchainImages);

INSTANTIATE_FUNCTION_SERIALISED(VkResult, vkQueuePresentKHR, VkQueue queue,
                                const VkPresentInfoKHR *pPresentInfo);
