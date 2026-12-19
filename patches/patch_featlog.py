p = "src/virtio/vulkan/vn_physical_device.c"
s = open(p).read()

old = """      feats->extendedDynamicState3RepresentativeFragmentTestEnable = false;
      feats->extendedDynamicState3ShadingRateImageEnable = false;
   }
}"""
new = """      feats->extendedDynamicState3RepresentativeFragmentTestEnable = false;
      feats->extendedDynamicState3ShadingRateImageEnable = false;
   }

   VN_VTEST_LOG(
      "features: geom=%d tess=%d dualSrc=%d logicOp=%d mdi=%d drawIndFirst=%d "
      "depthClamp=%d depthBiasClamp=%d fillNonSolid=%d depthBounds=%d "
      "multiVP=%d sampleRateShading=%d samplerAniso=%d clip=%d cull=%d bc=%d "
      "occlPrecise=%d indepBlend=%d fullDrawIdx=%d imgGather=%d varMSRate=%d "
      "xfb=%d geomStreams=%d cubeArr=%d fragStores=%d ssImgWriteWoFmt=%d "
      "ssImgReadWoFmt=%d fp64=%d int64=%d robust=%d drawParams=%d "
      "vpStores=%d hostQueryReset=%d timeline=%d depthClipEnable=%d "
      "vtxAttrDiv=%d cbc=%d cbcWoFmt=%d demote=%d memPrio=%d rob2=%d "
      "robImg2=%d nullD=%d",
      feats->geometryShader, feats->tessellationShader, feats->dualSrcBlend,
      feats->logicOp, feats->multiDrawIndirect,
      feats->drawIndirectFirstInstance, feats->depthClamp,
      feats->depthBiasClamp, feats->fillModeNonSolid, feats->depthBounds,
      feats->multiViewport, feats->sampleRateShading, feats->samplerAnisotropy,
      feats->shaderClipDistance, feats->shaderCullDistance,
      feats->textureCompressionBC, feats->occlusionQueryPrecise,
      feats->independentBlend, feats->fullDrawIndexUint32,
      feats->shaderImageGatherExtended, feats->variableMultisampleRate,
      feats->transformFeedback, feats->geometryStreams, feats->imageCubeArray,
      feats->fragmentStoresAndAtomics,
      feats->shaderStorageImageWriteWithoutFormat,
      feats->shaderStorageImageReadWithoutFormat, feats->shaderFloat64,
      feats->shaderInt64, feats->robustBufferAccess,
      feats->shaderDrawParameters, feats->vertexPipelineStoresAndAtomics,
      feats->hostQueryReset, feats->timelineSemaphore,
      feats->depthClipEnable, feats->vertexAttributeInstanceRateDivisor,
      feats->customBorderColors, feats->customBorderColorWithoutFormat,
      feats->shaderDemoteToHelperInvocation, feats->memoryPriority,
      feats->robustBufferAccess2, feats->robustImageAccess2,
      feats->nullDescriptor);
}"""
assert old in s
s = s.replace(old, new, 1)
open(p, "w").write(s)
print("feature log added")
