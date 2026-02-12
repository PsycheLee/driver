/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2026. All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#include "gtest/gtest.h"
#include "mockcpp/mockcpp.hpp"
#include "pipeline_top.h"
#include "securec.h"

class TestInit : public ::testing::Test 
{
protected:
    virtual void SetUp()
    {
    }

    virtual void TearDown()
    {
        GlobalMockObject::verify();
    }

public:
    static void SetUpTestCase()
    {
    }

    static void TearDownTestCase()
    {
    }
};


// UTGen生成测试用例唯一标识符: 40618ee2a75c40e8a53c33fd91399d2a
TEST_F(TestInit, TestResetPipeline_SResetAllPipelineComponents_CalledWithValidInputs) {
    // Given
    struct Top top;
    top.vpcStart = 1;

    struct Channel channel;
    channel.cache.en3d = 1;
    channel.cache.runMode = 1;
    channel.earlyRunEn = 0;

    struct PipeLine pipeline;
    pipeline.kernel.preCrop.hmin = 100;
    pipeline.kernel.preCrop.hmax = 200;
    pipeline.kernel.preCrop.vmin = 300;
    pipeline.kernel.preCrop.vmax = 400;

    pipeline.kernel.postCrop[MAIN_CHN].hmin = 100;
    pipeline.kernel.postCrop[MAIN_CHN].hmax = 200;
    pipeline.kernel.postCrop[MAIN_CHN].vmin = 300;
    pipeline.kernel.postCrop[MAIN_CHN].vmax = 400;

    pipeline.kernel.postCrop[SUB_CHN_1].hmin = 100;
    pipeline.kernel.postCrop[SUB_CHN_1].hmax = 200;
    pipeline.kernel.postCrop[SUB_CHN_1].vmin = 300;
    pipeline.kernel.postCrop[SUB_CHN_1].vmax = 400;

    pipeline.kernel.prePadding.bottomSize = 10;
    pipeline.kernel.prePadding.topSize = 10;
    pipeline.kernel.prePadding.rightSize = 10;
    pipeline.kernel.prePadding.leftSize = 10;

    pipeline.kernel.postPadding[MAIN_CHN].bottomSize = 10;
    pipeline.kernel.postPadding[MAIN_CHN].topSize = 10;
    pipeline.kernel.postPadding[MAIN_CHN].rightSize = 10;
    pipeline.kernel.postPadding[MAIN_CHN].leftSize = 10;

    pipeline.kernel.postPadding[SUB_CHN_1].bottomSize = 10;
    pipeline.kernel.postPadding[SUB_CHN_1].topSize = 10;
    pipeline.kernel.postPadding[SUB_CHN_1].rightSize = 10;
    pipeline.kernel.postPadding[SUB_CHN_1].leftSize = 10;

    pipeline.kernel.blend.en = 1;
    pipeline.kernel.flip.enX = 1;
    pipeline.kernel.flip.enY = 1;
    pipeline.kernel.convert.en = 1;
    pipeline.kernel.convert.scaleEn = 1;

    pipeline.kernel.resize[MAIN_CHN].en = 1;
    pipeline.kernel.resize[MAIN_CHN].splitEn = 1;

    pipeline.kernel.resize[SUB_CHN_1].en = 1;
    pipeline.kernel.resize[SUB_CHN_1].splitEn = 1;

    pipeline.kernel.yuvScale[MAIN_CHN].ihinc = 0x123456789ABCDEF0ULL;
    pipeline.kernel.yuvScale[MAIN_CHN].ivinc = 0x123456789ABCDEF0ULL;
    pipeline.kernel.yuvScale[MAIN_CHN].bypass = 0;

    pipeline.kernel.yuvScale[SUB_CHN_1].ihinc = 0x123456789ABCDEF0ULL;
    pipeline.kernel.yuvScale[SUB_CHN_1].ivinc = 0x123456789ABCDEF0ULL;
    pipeline.kernel.yuvScale[SUB_CHN_1].bypass = 0;

    pipeline.kernel.histogram.en = 1;
    pipeline.kernel.histogram.isYuvSum = 1;
    pipeline.kernel.histogram.maxminEn = 1;

    pipeline.kernel.dumpReg.en = 1;

    pipeline.kernel.lut.en = 1;
    pipeline.kernel.lut.posterizeEn = 1;
    pipeline.kernel.lut.cutoutEn = 1;
    pipeline.kernel.lut.lutSecondaryPointerEn = 1;

    pipeline.kernel.filter.en = 1;
    pipeline.kernel.pyramid.en = 1;

    pipeline.kernel.hsv.hueEn = 1;
    pipeline.kernel.hsv.satEn = 1;
    pipeline.kernel.hsv.hsv2rgbEn = 1;
    pipeline.kernel.hsv.rgb2hsvEn = 1;

    pipeline.kernel.pixaug.enhance.en = 1;
    pipeline.kernel.pixaug.contrast.en = 1;
    pipeline.kernel.pixaug.contrastV2.secondaryPointerEn = 1;
    pipeline.kernel.pixaug.transform.en = 1;
    pipeline.kernel.pixaug.normalize.en = 1;
    pipeline.kernel.pixaug.clip.en = 1;

    pipeline.kernel.affine.en = 1;
    pipeline.kernel.affine.en3d = 1;

    pipeline.kernel.mosaic.mosaicRegion[0].en = 1;

    pipeline.kernel.cover.coverRegion[0].en = 1;

    pipeline.kernel.osd.osdRegion[0].en = 1;
    pipeline.kernel.osd.osdRegion[0].osdCsc.en = 1;

    pipeline.kernel.rotate.en = 1;
    pipeline.kernel.dataTransform.mode = 1;
    pipeline.kernel.dataTransform.en = 1;

    pipeline.input.in0Csc.en = 1;
    pipeline.input.in1Csc.en = 1;
    pipeline.output[MAIN_CHN].csc.en = 1;
    pipeline.output[SUB_CHN_1].csc.en = 1;
    pipeline.output[SUB_CHN_2].csc.en = 1;

    pipeline.input.in0IrCsc.en = 1;
    pipeline.input.in0IrCsc.readEn = 1;

    pipeline.kernel.level2Pointer.srcEn = 1;
    pipeline.kernel.level2Pointer.dstEn = 1;

    // When
    reset_pipeline(&top, &channel, &pipeline);

    // Then
    EXPECT_EQ(top.vpcStart, 0);
    EXPECT_EQ(channel.cache.en3d, 0);
    EXPECT_EQ(channel.cache.runMode, 0);
    EXPECT_EQ(channel.earlyRunEn, 1);

    EXPECT_EQ(pipeline.kernel.preCrop.hmin, 0);
    EXPECT_EQ(pipeline.kernel.preCrop.hmax, 0xFFFF);
    EXPECT_EQ(pipeline.kernel.preCrop.vmin, 0);
    EXPECT_EQ(pipeline.kernel.preCrop.vmax, 0xFFFF);

    EXPECT_EQ(pipeline.kernel.postCrop[MAIN_CHN].hmin, 0);
    EXPECT_EQ(pipeline.kernel.postCrop[MAIN_CHN].hmax, 0xFFFF);
    EXPECT_EQ(pipeline.kernel.postCrop[MAIN_CHN].vmin, 0);
    EXPECT_EQ(pipeline.kernel.postCrop[MAIN_CHN].vmax, 0xFFFF);

    EXPECT_EQ(pipeline.kernel.postCrop[SUB_CHN_1].hmin, 0);
    EXPECT_EQ(pipeline.kernel.postCrop[SUB_CHN_1].hmax, 0xFFFF);
    EXPECT_EQ(pipeline.kernel.postCrop[SUB_CHN_1].vmin, 0);
    EXPECT_EQ(pipeline.kernel.postCrop[SUB_CHN_1].vmax, 0xFFFF);

    EXPECT_EQ(pipeline.kernel.prePadding.bottomSize, 0);
    EXPECT_EQ(pipeline.kernel.prePadding.topSize, 0);
    EXPECT_EQ(pipeline.kernel.prePadding.rightSize, 0);
    EXPECT_EQ(pipeline.kernel.prePadding.leftSize, 0);

    EXPECT_EQ(pipeline.kernel.postPadding[MAIN_CHN].bottomSize, 0);
    EXPECT_EQ(pipeline.kernel.postPadding[MAIN_CHN].topSize, 0);
    EXPECT_EQ(pipeline.kernel.postPadding[MAIN_CHN].rightSize, 0);
    EXPECT_EQ(pipeline.kernel.postPadding[MAIN_CHN].leftSize, 0);

    EXPECT_EQ(pipeline.kernel.postPadding[SUB_CHN_1].bottomSize, 0);
    EXPECT_EQ(pipeline.kernel.postPadding[SUB_CHN_1].topSize, 0);
    EXPECT_EQ(pipeline.kernel.postPadding[SUB_CHN_1].rightSize, 0);
    EXPECT_EQ(pipeline.kernel.postPadding[SUB_CHN_1].leftSize, 0);

    EXPECT_EQ(pipeline.kernel.blend.en, 0);
    EXPECT_EQ(pipeline.kernel.flip.enX, 0);
    EXPECT_EQ(pipeline.kernel.flip.enY, 0);
    EXPECT_EQ(pipeline.kernel.convert.en, 0);
    EXPECT_EQ(pipeline.kernel.convert.scaleEn, 0);

    EXPECT_EQ(pipeline.kernel.resize[MAIN_CHN].en, 0);
    EXPECT_EQ(pipeline.kernel.resize[MAIN_CHN].splitEn, 0);

    EXPECT_EQ(pipeline.kernel.resize[SUB_CHN_1].en, 0);
    EXPECT_EQ(pipeline.kernel.resize[SUB_CHN_1].splitEn, 0);

    EXPECT_EQ(pipeline.kernel.yuvScale[MAIN_CHN].ihinc, SCALER_RADIO_1_TIME);
    EXPECT_EQ(pipeline.kernel.yuvScale[MAIN_CHN].ivinc, SCALER_RADIO_1_TIME);
    EXPECT_EQ(pipeline.kernel.yuvScale[MAIN_CHN].bypass, YUV_SCALER_BYPASS);

    EXPECT_EQ(pipeline.kernel.yuvScale[SUB_CHN_1].ihinc, SCALER_RADIO_1_TIME);
    EXPECT_EQ(pipeline.kernel.yuvScale[SUB_CHN_1].ivinc, SCALER_RADIO_1_TIME);
    EXPECT_EQ(pipeline.kernel.yuvScale[SUB_CHN_1].bypass, YUV_SCALER_BYPASS);

    EXPECT_EQ(pipeline.kernel.histogram.en, 0);
    EXPECT_EQ(pipeline.kernel.histogram.isYuvSum, 0);
    EXPECT_EQ(pipeline.kernel.histogram.maxminEn, 0);

    EXPECT_EQ(pipeline.kernel.dumpReg.en, 0);

    EXPECT_EQ(pipeline.kernel.lut.en, 0);
    EXPECT_EQ(pipeline.kernel.lut.posterizeEn, 0);
    EXPECT_EQ(pipeline.kernel.lut.cutoutEn, 0);
    EXPECT_EQ(pipeline.kernel.lut.lutSecondaryPointerEn, 0);

    EXPECT_EQ(pipeline.kernel.filter.en, 0);
    EXPECT_EQ(pipeline.kernel.pyramid.en, 0);

    EXPECT_EQ(pipeline.kernel.hsv.hueEn, 0);
    EXPECT_EQ(pipeline.kernel.hsv.satEn, 0);
    EXPECT_EQ(pipeline.kernel.hsv.hsv2rgbEn, 0);
    EXPECT_EQ(pipeline.kernel.hsv.rgb2hsvEn, 0);

    EXPECT_EQ(pipeline.kernel.pixaug.enhance.en, 0);
    EXPECT_EQ(pipeline.kernel.pixaug.contrast.en, 0);
    EXPECT_EQ(pipeline.kernel.pixaug.contrastV2.secondaryPointerEn, 0);
    EXPECT_EQ(pipeline.kernel.pixaug.transform.en, 0);
    EXPECT_EQ(pipeline.kernel.pixaug.normalize.en, 0);
    EXPECT_EQ(pipeline.kernel.pixaug.clip.en, 0);

    EXPECT_EQ(pipeline.kernel.affine.en, 0);
    EXPECT_EQ(pipeline.kernel.affine.en3d, 0);

    EXPECT_EQ(pipeline.kernel.mosaic.mosaicRegion[0].en, 0);

    EXPECT_EQ(pipeline.kernel.cover.coverRegion[0].en, 0);

    EXPECT_EQ(pipeline.kernel.osd.osdRegion[0].en, 0);
    EXPECT_EQ(pipeline.kernel.osd.osdRegion[0].osdCsc.en, 0);

    EXPECT_EQ(pipeline.kernel.rotate.en, 0);
    EXPECT_EQ(pipeline.kernel.dataTransform.mode, 0);
    EXPECT_EQ(pipeline.kernel.dataTransform.en, 0);

    EXPECT_EQ(pipeline.input.in0Csc.en, 0);
    EXPECT_EQ(pipeline.input.in1Csc.en, 0);
    EXPECT_EQ(pipeline.output[MAIN_CHN].csc.en, 0);
    EXPECT_EQ(pipeline.output[SUB_CHN_1].csc.en, 0);
    EXPECT_EQ(pipeline.output[SUB_CHN_2].csc.en, 0);

    EXPECT_EQ(pipeline.input.in0IrCsc.en, 0);
    EXPECT_EQ(pipeline.input.in0IrCsc.readEn, 0);

    EXPECT_EQ(pipeline.kernel.level2Pointer.srcEn, 0);
    EXPECT_EQ(pipeline.kernel.level2Pointer.dstEn, 0);
}


// UTGen生成测试用例唯一标识符: 72c75de19e604270a0e7fc9e570fc29d
TEST_F(TestInit, TestResetPipeline_SNotCrash_NullPointersPassed) {
    // Given
    struct Top top;
    top.vpcStart = 1;

    struct Channel channel;
    channel.cache.en3d = 1;
    channel.cache.runMode = 1;
    channel.earlyRunEn = 0;

    // When
    reset_pipeline(&top, &channel, nullptr);

    // Then
    // 不做任何断言，因为函数不会崩溃即可
}


// UTGen生成测试用例唯一标识符: c941242d2ab74c79a45bd25ec159099d
TEST_F(TestInit, TestResetPipeline_SResetOnlySpecificFields_PartialStructuresAreModified) {
    // Given
    struct Top top;
    top.vpcStart = 1;

    struct Channel channel;
    channel.cache.en3d = 1;
    channel.cache.runMode = 1;
    channel.earlyRunEn = 0;

    struct PipeLine pipeline;
    pipeline.kernel.preCrop.hmin = 100;
    pipeline.kernel.resize[MAIN_CHN].en = 1;
    pipeline.kernel.yuvScale[MAIN_CHN].ihinc = 0x123456789ABCDEF0ULL;

    // When
    reset_pipeline(&top, &channel, &pipeline);

    // Then
    EXPECT_EQ(top.vpcStart, 0);
    EXPECT_EQ(channel.cache.en3d, 0);
    EXPECT_EQ(channel.cache.runMode, 0);
    EXPECT_EQ(channel.earlyRunEn, 1);

    EXPECT_EQ(pipeline.kernel.preCrop.hmin, 0);
    EXPECT_EQ(pipeline.kernel.resize[MAIN_CHN].en, 0);
    EXPECT_EQ(pipeline.kernel.yuvScale[MAIN_CHN].ihinc, SCALER_RADIO_1_TIME);
}

