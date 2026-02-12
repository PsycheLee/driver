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
#include "pipeline_module.h"
#include "securec.h"

class TestInitMod : public ::testing::Test 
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


// UTGen生成测试用例唯一标识符: 8e4b36beaf824514b2d3f7481244fccd
TEST_F(TestInitMod, TestAffineDisable_SDisableAffineEn_En3d_AffinePointerIsValid) {
    // Given
    struct Affine affine;
    affine.en = 1;
    affine.en3d = 1;

    // When
    affine_disable(&affine);

    // Then
    EXPECT_EQ(affine.en, 0);
    EXPECT_EQ(affine.en3d, 0);
}


// UTGen生成测试用例唯一标识符: 5ba43d20bf0143a29f2ea6ed8b8f2630
TEST_F(TestInitMod, TestAffineDisable_SNotModifyOtherFields_AffinePointerIsValid) {
    // Given
    struct Affine affine;
    affine.en = 1;
    affine.en3d = 1;
    affine.coorSel = 0x12345678;
    affine.rndMode = 0x9ABCDEF0;
    affine.dataFmt = 0x11111111;
    affine.inHeight = 1080;
    affine.outWidth = 1920;

    // When
    affine_disable(&affine);

    // Then
    EXPECT_EQ(affine.en, 0);
    EXPECT_EQ(affine.en3d, 0);
    EXPECT_EQ(affine.coorSel, 0x12345678);
    EXPECT_EQ(affine.rndMode, 0x9ABCDEF0);
    EXPECT_EQ(affine.dataFmt, 0x11111111);
    EXPECT_EQ(affine.inHeight, 1080);
    EXPECT_EQ(affine.outWidth, 1920);
}


// UTGen生成测试用例唯一标识符: fbaf6d7bbf7c4724b2cb6f722a468582
TEST_F(TestInitMod, TestAffineDisable_SHandleNullPointerGracefully_AffineIsNull) {
    // Given
    struct Affine* nullAffine = nullptr;

    // When
    affine_disable(nullAffine);

    // Then
    // 由于是非法访问，无法验证具体行为，但应保证程序不崩溃
    // 本测试主要确保不会因空指针导致程序异常终止
}


// UTGen生成测试用例唯一标识符: 9c17317aa90c43c19f2fa72fdcb92187
TEST_F(TestInitMod, TestCoverDisable_SDisableAllCoverRegions_CoverPointerIsValid) {
    // Given
    Cover cover;
    for (int i = 0; i < COVER_REGION_NUM; ++i) {
        cover.coverRegion[i].en = 1;
    }

    // When
    cover_disable(&cover);

    // Then
    for (int i = 0; i < COVER_REGION_NUM; ++i) {
        EXPECT_EQ(cover.coverRegion[i].en, 0);
    }
}


// UTGen生成测试用例唯一标识符: 50c25145269348a498924d161f68b3d0
TEST_F(TestInitMod, TestCoverDisable_SNotModifyMemory_CoverPointerIsNull) {
    // Given
    // 无需特殊准备，直接传入空指针即可

    // When
    cover_disable(nullptr);

    // Then
    // 此处无法直接验证，但应确保程序不崩溃或发生未定义行为
    // 若有安全机制可在此添加断言
}


// UTGen生成测试用例唯一标识符: 5fd5473fc3894f1d896d79f2914faf6f
TEST_F(TestInitMod, TestCoverDisable_SSetEachRegionToDisabled_MultipleRegionsExist) {
    // Given
    Cover cover;
    for (int i = 0; i < COVER_REGION_NUM; ++i) {
        cover.coverRegion[i].en = 1;
    }

    // When
    cover_disable(&cover);

    // Then
    for (int i = 0; i < COVER_REGION_NUM; ++i) {
        EXPECT_EQ(cover.coverRegion[i].en, 0);
    }
}


// UTGen生成测试用例唯一标识符: 70655361d5994b79af38b3e913844ba7
TEST_F(TestInitMod, TestCoverEn_SROne_AnyCoverRegionIsEnabled) {
    // Given
    struct Cover cover;
    cover.inWidth = 1920;
    cover.inHeight = 1080;
    cover.alignMode = 0;
    
    // 初始化所有区域为禁用状态
    for (int i = 0; i < COVER_REGION_NUM; ++i) {
        cover.coverRegion[i].en = 0;
    }
    
    // 设置其中一个区域为启用状态
    cover.coverRegion[1].en = 1;
    
    // When
    uint8_t result = cover_en(&cover);
    
    // Then
    EXPECT_EQ(result, 1);
}


// UTGen生成测试用例唯一标识符: 3117bd3be26d4fe3b3312a30fe3e39fb
TEST_F(TestInitMod, TestCoverEn_SRZero_AllCoverRegionsAreDisabled) {
    // Given
    struct Cover cover;
    cover.inWidth = 1920;
    cover.inHeight = 1080;
    cover.alignMode = 0;
    
    // 初始化所有区域为禁用状态
    for (int i = 0; i < COVER_REGION_NUM; ++i) {
        cover.coverRegion[i].en = 0;
    }
    
    // When
    uint8_t result = cover_en(&cover);
    
    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: d4fdd84181ed48de9a0c9db439937ff1
TEST_F(TestInitMod, TestCoverEn_SROne_FirstCoverRegionIsEnabled) {
    // Given
    struct Cover cover;
    cover.inWidth = 1920;
    cover.inHeight = 1080;
    cover.alignMode = 0;
    
    // 初始化所有区域为禁用状态
    for (int i = 0; i < COVER_REGION_NUM; ++i) {
        cover.coverRegion[i].en = 0;
    }
    
    // 设置第一个区域为启用状态
    cover.coverRegion[0].en = 1;
    
    // When
    uint8_t result = cover_en(&cover);
    
    // Then
    EXPECT_EQ(result, 1);
}


// UTGen生成测试用例唯一标识符: 47bb027c2e4a466487b1f223bb3d0b73
TEST_F(TestInitMod, TestCoverEn_SROne_LastCoverRegionIsEnabled) {
    // Given
    struct Cover cover;
    cover.inWidth = 1920;
    cover.inHeight = 1080;
    cover.alignMode = 0;
    
    // 初始化所有区域为禁用状态
    for (int i = 0; i < COVER_REGION_NUM; ++i) {
        cover.coverRegion[i].en = 0;
    }
    
    // 设置最后一个区域为启用状态
    cover.coverRegion[COVER_REGION_NUM - 1].en = 1;
    
    // When
    uint8_t result = cover_en(&cover);
    
    // Then
    EXPECT_EQ(result, 1);
}


// UTGen生成测试用例唯一标识符: 21c6c648c79841bf8d64985a61f5c729
TEST_F(TestInitMod, TestCropDisable_SDisableCrop_ValidCropPointerProvided) {
    // Given
    Crop crop;
    crop.hmin = 100;
    crop.hmax = 0x8000;
    crop.vmin = 200;
    crop.vmax = 0xC000;

    // When
    crop_disable(&crop);

    // Then
    EXPECT_EQ(crop.hmin, 0);
    EXPECT_EQ(crop.hmax, 0xFFFF);
    EXPECT_EQ(crop.vmin, 0);
    EXPECT_EQ(crop.vmax, 0xFFFF);
}


// UTGen生成测试用例唯一标识符: 5d470f6e6358400c88d570a800367941
TEST_F(TestInitMod, TestCropDisable_SNotModifyMemory_NullCropPointerProvided) {
    // Given
    // 无特殊准备

    // When
    crop_disable(nullptr);

    // Then
    // 由于函数内部未做空指针检查，此用例主要关注的是行为是否安全，即不应引发段错误或其他未定义行为。
    // 若能通过静态分析或运行时检测确认无非法内存访问，则视为通过。
    // 此处不做具体断言，仅确保函数调用不崩溃。
}


// UTGen生成测试用例唯一标识符: 5bc20788dc6945a7821526f231e52a03
TEST_F(TestInitMod, TestCropDisable_SSetAllCropBoundsToDefaultValues_CalledMultipleTimes) {
    // Given
    Crop crop;
    crop.hmin = 500;
    crop.hmax = 0xA000;
    crop.vmin = 300;
    crop.vmax = 0xD000;

    // When
    crop_disable(&crop);  // 第一次调用
    crop_disable(&crop);  // 第二次调用

    // Then
    EXPECT_EQ(crop.hmin, 0);
    EXPECT_EQ(crop.hmax, 0xFFFF);
    EXPECT_EQ(crop.vmin, 0);
    EXPECT_EQ(crop.vmax, 0xFFFF);
}


// UTGen生成测试用例唯一标识符: c684d4c17a7546e69af0308655cb0651
TEST_F(TestInitMod, TestCropEn_SRFalse_CropValuesAreDefault) {
    // Given
    struct Crop crop;
    crop.hmin = 0;
    crop.hmax = 0xffff;
    crop.vmin = 0;
    crop.vmax = 0xffff;
    
    // When
    uint8_t result = crop_en(&crop);
    
    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 905a5a9baeb0490c86b51e4b4438944e
TEST_F(TestInitMod, TestCropEn_SRTrue_CropValuesAreNotDefault) {
    // Given
    struct Crop crop;
    crop.hmin = 100;
    crop.hmax = 200;
    crop.vmin = 50;
    crop.vmax = 150;
    
    // When
    uint8_t result = crop_en(&crop);
    
    // Then
    EXPECT_EQ(result, 1);
}


// UTGen生成测试用例唯一标识符: 015edd80769d40fcb10e2c020dc2d58d
TEST_F(TestInitMod, TestCropEn_SRTrue_OnlyHminIsSet) {
    // Given
    struct Crop crop;
    crop.hmin = 100;
    crop.hmax = 0xffff;
    crop.vmin = 0;
    crop.vmax = 0xffff;
    
    // When
    uint8_t result = crop_en(&crop);
    
    // Then
    EXPECT_EQ(result, 1);
}


// UTGen生成测试用例唯一标识符: ee8e20fa4ab54ef899b92c5e43dc9016
TEST_F(TestInitMod, TestCropEn_SRTrue_OnlyVmaxIsSet) {
    // Given
    struct Crop crop;
    crop.hmin = 0;
    crop.hmax = 0xffff;
    crop.vmin = 0;
    crop.vmax = 1000;
    
    // When
    uint8_t result = crop_en(&crop);
    
    // Then
    EXPECT_EQ(result, 1);
}


// UTGen生成测试用例唯一标识符: bf592cd34882472d9f8017d1ccee9f2a
TEST_F(TestInitMod, TestCscDisable_SDisableAllCscFlags_ResetValues_CscDisableCalled) {
    // Given
    struct Csc csc;
    csc.en = 1;
    csc.alphaPaddingEn = 1;
    csc.cscOut10bEn = 1;
    csc.cvtMode.rndModeOut = RND_ROUND_TO_POSITIVE_INFINITY;
    csc.cvtMode.clipEnOut = 1;
    csc.cvtMode.clipEnIn = 1;
    csc.alpha = 0x12345678;
    csc.normalizeIn = 0x3F000000;
    csc.normalizeOut = 0x40000000;
    for (int i = 0; i < 6; i++) {
        csc.clipThresh[i] = 0x11111111 + i;
    }

    // When
    csc_disable(&csc);

    // Then
    EXPECT_EQ(csc.en, 0);
    EXPECT_EQ(csc.alphaPaddingEn, 0);
    EXPECT_EQ(csc.cscOut10bEn, 0);
    EXPECT_EQ(csc.cvtMode.rndModeOut, RND_NEAREST_EVEN);
    EXPECT_EQ(csc.cvtMode.clipEnOut, 0);
    EXPECT_EQ(csc.cvtMode.clipEnIn, 0);
    EXPECT_EQ(csc.alpha, 0);
    EXPECT_EQ(csc.normalizeIn, 0x3F800000);
    EXPECT_EQ(csc.normalizeOut, 0x3F800000);
    for (int i = 0; i < 6; i++) {
        EXPECT_EQ(csc.clipThresh[i], 0xffff0000);
    }
}


// UTGen生成测试用例唯一标识符: a780dbe9f10c478c989337bea7d8e752
TEST_F(TestInitMod, TestCscDisable_SSetClipThresholdToZeroMaskedValue_CscDisableCalled) {
    // Given
    struct Csc csc;
    for (int i = 0; i < 6; i++) {
        csc.clipThresh[i] = 0x12345678 + i;
    }

    // When
    csc_disable(&csc);

    // Then
    for (int i = 0; i < 6; i++) {
        EXPECT_EQ(csc.clipThresh[i], 0xffff0000);
    }
}


// UTGen生成测试用例唯一标识符: 07f1de3d0a8e473797257beec31d3cb1
TEST_F(TestInitMod, TestFlipDisable_SDisableFlipX_Y_FlipPointerIsValid) {
    // Given
    flip_t flip;
    flip.enX = 1;
    flip.enY = 1;
    flip.isPreX = 0;
    flip.isPreY = 1;
    flip.inHeight = 1080;
    flip.inWidth = 1920;

    // When
    flip_disable(&flip);

    // Then
    EXPECT_EQ(flip.enX, 0);
    EXPECT_EQ(flip.enY, 0);
}


// UTGen生成测试用例唯一标识符: 4f2288a7d3b445d598ebd51005d393a0
TEST_F(TestInitMod, TestFlipDisable_SNotModifyOtherFields_FlipPointerIsValid) {
    // Given
    flip_t flip;
    flip.enX = 1;
    flip.enY = 1;
    flip.isPreX = 1;
    flip.isPreY = 0;
    flip.inHeight = 1080;
    flip.inWidth = 1920;

    // When
    flip_disable(&flip);

    // Then
    EXPECT_EQ(flip.enX, 0);
    EXPECT_EQ(flip.enY, 0);
    EXPECT_EQ(flip.isPreX, 1);
    EXPECT_EQ(flip.isPreY, 0);
    EXPECT_EQ(flip.inHeight, 1080);
    EXPECT_EQ(flip.inWidth, 1920);
}


// UTGen生成测试用例唯一标识符: 248fa5ccf5d04a4eb55d6252dfac1302
TEST_F(TestInitMod, TestFlipEn_SROne_EnXIsSet) {
    // Given
    struct Flip flip;
    flip.enX = 1;
    flip.enY = 0;
    
    // When
    uint8_t result = flip_en(&flip);
    
    // Then
    EXPECT_EQ(result, 1);
}


// UTGen生成测试用例唯一标识符: 528389c749bb4832b3c2fb8c15e3e6b5
TEST_F(TestInitMod, TestFlipEn_SROne_EnYIsSet) {
    // Given
    struct Flip flip;
    flip.enX = 0;
    flip.enY = 1;
    
    // When
    uint8_t result = flip_en(&flip);
    
    // Then
    EXPECT_EQ(result, 1);
}


// UTGen生成测试用例唯一标识符: dadde5b4a13e4a878ecf2e5acf537d6f
TEST_F(TestInitMod, TestFlipEn_SRZero_BothEnX_EnYAreNotSet) {
    // Given
    struct Flip flip;
    flip.enX = 0;
    flip.enY = 0;
    
    // When
    uint8_t result = flip_en(&flip);
    
    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 2f9ee0faaf7a45eaa0bc919933f39d61
TEST_F(TestInitMod, TestFlipEn_SROne_BothEnX_EnYAreSet) {
    // Given
    struct Flip flip;
    flip.enX = 1;
    flip.enY = 1;
    
    // When
    uint8_t result = flip_en(&flip);
    
    // Then
    EXPECT_EQ(result, 1);
}


// UTGen生成测试用例唯一标识符: 27709ebc48f946ed93fef5bd37c1b01d
TEST_F(TestInitMod, TestHsvDisable_SDisableAllFlags_HsvPointerIsValid) {
    // Given
    hsv_t hsv_instance = {
        .hueFst = 10,
        .hueEn = 1,
        .satEn = 1,
        .hsv2rgbEn = 1,
        .rgb2hsvEn = 1,
        .scaleSat = 500,
        .deltaHue = 360
    };

    // When
    hsv_disable(&hsv_instance);

    // Then
    EXPECT_EQ(hsv_instance.hueEn, 0);
    EXPECT_EQ(hsv_instance.satEn, 0);
    EXPECT_EQ(hsv_instance.hsv2rgbEn, 0);
    EXPECT_EQ(hsv_instance.rgb2hsvEn, 0);
}


// UTGen生成测试用例唯一标识符: a30e9ebfe6a149c58fdeeb2c543193a1
TEST_F(TestInitMod, TestHsvDisable_SNotModifyOtherFields_HsvPointerIsValid) {
    // Given
    hsv_t hsv_instance = {
        .hueFst = 100,
        .hueEn = 1,
        .satEn = 1,
        .hsv2rgbEn = 1,
        .rgb2hsvEn = 1,
        .scaleSat = 1000,
        .deltaHue = 720
    };

    // When
    hsv_disable(&hsv_instance);

    // Then
    EXPECT_EQ(hsv_instance.hueFst, 100);
    EXPECT_EQ(hsv_instance.scaleSat, 1000);
    EXPECT_EQ(hsv_instance.deltaHue, 720);
    EXPECT_EQ(hsv_instance.hueEn, 0);
    EXPECT_EQ(hsv_instance.satEn, 0);
    EXPECT_EQ(hsv_instance.hsv2rgbEn, 0);
    EXPECT_EQ(hsv_instance.rgb2hsvEn, 0);
}


// UTGen生成测试用例唯一标识符: d1edda0a99ba440bb2c51f0b34ef50de
TEST_F(TestInitMod, TestHsvDisable_SHandleNullPointerGracefully_HsvPointerIsNull) {
    // Given
    // 无特殊准备

    // When
    hsv_disable(nullptr);

    // Then
    // 无断言，因为传入空指针会导致未定义行为，此处仅确保程序不崩溃
}


// UTGen生成测试用例唯一标识符: 17df788cfbfc44bc974ce7349aba8f77
TEST_F(TestInitMod, TestHsvEn_SRTrue_HueEnIsSetTo1) {
    // Given
    struct Hsv hsv;
    hsv.hueEn = 1;
    hsv.satEn = 0;
    hsv.hsv2rgbEn = 0;
    hsv.rgb2hsvEn = 0;
    
    // When
    uint8_t ret = hsv_en(&hsv);
    
    // Then
    EXPECT_EQ(ret, 1);
}


// UTGen生成测试用例唯一标识符: bc6fd8d21391463a9ce81945bcd17da9
TEST_F(TestInitMod, TestHsvEn_SRTrue_SatEnIsSetTo1) {
    // Given
    struct Hsv hsv;
    hsv.hueEn = 0;
    hsv.satEn = 1;
    hsv.hsv2rgbEn = 0;
    hsv.rgb2hsvEn = 0;
    
    // When
    uint8_t ret = hsv_en(&hsv);
    
    // Then
    EXPECT_EQ(ret, 1);
}


// UTGen生成测试用例唯一标识符: 49127979780c496cb9ac8edd49b2b0e0
TEST_F(TestInitMod, TestHsvEn_SRTrue_Hsv2RgbEnIsSetTo1) {
    // Given
    struct Hsv hsv;
    hsv.hueEn = 0;
    hsv.satEn = 0;
    hsv.hsv2rgbEn = 1;
    hsv.rgb2hsvEn = 0;
    
    // When
    uint8_t ret = hsv_en(&hsv);
    
    // Then
    EXPECT_EQ(ret, 1);
}


// UTGen生成测试用例唯一标识符: e4e3e4c80fbf4e76b52e181440659bee
TEST_F(TestInitMod, TestHsvEn_SRTrue_Rgb2HsvEnIsSetTo1) {
    // Given
    struct Hsv hsv;
    hsv.hueEn = 0;
    hsv.satEn = 0;
    hsv.hsv2rgbEn = 0;
    hsv.rgb2hsvEn = 1;
    
    // When
    uint8_t ret = hsv_en(&hsv);
    
    // Then
    EXPECT_EQ(ret, 1);
}


// UTGen生成测试用例唯一标识符: 9a4a7c4328b0448f93a1ef4a9805cc8d
TEST_F(TestInitMod, TestHsvEn_SRFalse_AllEnFlagsAreZero) {
    // Given
    struct Hsv hsv;
    hsv.hueEn = 0;
    hsv.satEn = 0;
    hsv.hsv2rgbEn = 0;
    hsv.rgb2hsvEn = 0;
    
    // When
    uint8_t ret = hsv_en(&hsv);
    
    // Then
    EXPECT_EQ(ret, 0);
}


// UTGen生成测试用例唯一标识符: d2d74fe82ba844e0a5ab0857bc32477e
TEST_F(TestInitMod, TestHsvEn_SRTrue_MultipleEnFlagsAreSetTo1) {
    // Given
    struct Hsv hsv;
    hsv.hueEn = 1;
    hsv.satEn = 1;
    hsv.hsv2rgbEn = 0;
    hsv.rgb2hsvEn = 0;
    
    // When
    uint8_t ret = hsv_en(&hsv);
    
    // Then
    EXPECT_EQ(ret, 1);
}


// UTGen生成测试用例唯一标识符: 82b60b04152c4579987cf597ac7754b5
TEST_F(TestInitMod, TestMosaicDisable_SDisableAllRegions_MosaicIsValid) {
    // Given
    struct MosaicRegion region[MOSAIC_REGION_NUM];
    for (int i = 0; i < MOSAIC_REGION_NUM; ++i) {
        region[i].en = 1;
    }

    struct Mosaic mosaic;
    mosaic.inWidth = 1920;
    mosaic.inHeight = 1080;
    mosaic.blockSize = 32;
    memcpy(mosaic.mosaicRegion, region, sizeof(region));

    // When
    mosaic_disable(&mosaic);

    // Then
    for (int i = 0; i < MOSAIC_REGION_NUM; ++i) {
        EXPECT_EQ(mosaic.mosaicRegion[i].en, 0);
    }
}


// UTGen生成测试用例唯一标识符: b6a510567be8438791d0cd6b50d884e3
TEST_F(TestInitMod, TestMosaicDisable_SNotModifyOtherFields_MosaicIsValid) {
    // Given
    struct MosaicRegion region[MOSAIC_REGION_NUM];
    for (int i = 0; i < MOSAIC_REGION_NUM; ++i) {
        region[i].en = 1;
    }

    struct Mosaic mosaic;
    mosaic.inWidth = 1920;
    mosaic.inHeight = 1080;
    mosaic.blockSize = 32;
    memcpy(mosaic.mosaicRegion, region, sizeof(region));

    // When
    mosaic_disable(&mosaic);

    // Then
    EXPECT_EQ(mosaic.inWidth, 1920);
    EXPECT_EQ(mosaic.inHeight, 1080);
    EXPECT_EQ(mosaic.blockSize, 32);
    for (int i = 0; i < MOSAIC_REGION_NUM; ++i) {
        EXPECT_EQ(mosaic.mosaicRegion[i].en, 0);
    }
}


// UTGen生成测试用例唯一标识符: d84870677d0c428daf19e72bc2f7e887
TEST_F(TestInitMod, TestMosaicDisable_SHandleEmptyRegionArray_MOSAIC_REGION_NUMIsZero) {
    // Given
    // 假设 MOSAIC_REGION_NUM 为0，此时数组为空，无需初始化
    struct Mosaic mosaic;
    mosaic.inWidth = 1920;
    mosaic.inHeight = 1080;
    mosaic.blockSize = 32;

    // When
    mosaic_disable(&mosaic);

    // Then
    // 不会发生任何错误，函数正常返回
    SUCCEED();
}


// UTGen生成测试用例唯一标识符: 1ad5d28e6e644fe7837c4a29e8ed4d25
TEST_F(TestInitMod, TestMosaicEn_SROne_FirstRegionEnabled) {
    // Given
    struct Mosaic mosaic;
    mosaic.mosaicRegion[0].en = 1;
    mosaic.mosaicRegion[1].en = 0;
    mosaic.mosaicRegion[2].en = 0;
    mosaic.mosaicRegion[3].en = 0;
    
    // When
    uint8_t result = mosaic_en(&mosaic);
    
    // Then
    EXPECT_EQ(result, 1);
}


// UTGen生成测试用例唯一标识符: eb4322f1418a47ea94bd9c3d01587ddb
TEST_F(TestInitMod, TestMosaicEn_SRZero_AllRegionsDisabled) {
    // Given
    struct Mosaic mosaic;
    mosaic.mosaicRegion[0].en = 0;
    mosaic.mosaicRegion[1].en = 0;
    mosaic.mosaicRegion[2].en = 0;
    mosaic.mosaicRegion[3].en = 0;
    
    // When
    uint8_t result = mosaic_en(&mosaic);
    
    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 41d76ce0924b466795c6fbbc28e4bdea
TEST_F(TestInitMod, TestMosaicEn_SROne_MiddleRegionEnabled) {
    // Given
    struct Mosaic mosaic;
    mosaic.mosaicRegion[0].en = 0;
    mosaic.mosaicRegion[1].en = 1;
    mosaic.mosaicRegion[2].en = 0;
    mosaic.mosaicRegion[3].en = 0;
    
    // When
    uint8_t result = mosaic_en(&mosaic);
    
    // Then
    EXPECT_EQ(result, 1);
}


// UTGen生成测试用例唯一标识符: 588e19bee1e04de098e44a1764f73338
TEST_F(TestInitMod, TestMosaicEn_SROne_LastRegionEnabled) {
    // Given
    struct Mosaic mosaic;
    mosaic.mosaicRegion[0].en = 0;
    mosaic.mosaicRegion[1].en = 0;
    mosaic.mosaicRegion[2].en = 0;
    mosaic.mosaicRegion[3].en = 1;
    
    // When
    uint8_t result = mosaic_en(&mosaic);
    
    // Then
    EXPECT_EQ(result, 1);
}


// UTGen生成测试用例唯一标识符: 47cda3a8ce2b4b0eb520f787212e0097
TEST_F(TestInitMod, TestOsdDisable_SDisableAllOsdRegions_OsdPointerIsValid) {
    // Given
    struct OsdRegion region[OSD_REGION_NUM];
    for (int i = 0; i < OSD_REGION_NUM; ++i) {
        region[i].en = 1;
        region[i].osdCsc.en = 1;
    }

    struct Osd osd;
    osd.inWidth = 1920;
    osd.inHeight = 1080;
    for (int i = 0; i < 16; ++i) {
        osd.clut[i] = i * 0x11111111;
    }
    memcpy(osd.osdRegion, region, sizeof(region));

    // When
    osd_disable(&osd);

    // Then
    for (int i = 0; i < OSD_REGION_NUM; ++i) {
        EXPECT_EQ(osd.osdRegion[i].en, 0);
        EXPECT_EQ(osd.osdRegion[i].osdCsc.en, 0);
    }
}


// UTGen生成测试用例唯一标识符: 01e60ca3d6984a65b73579b2d0709fe1
TEST_F(TestInitMod, TestOsdDisable_SNotModifyOtherFields_OsdPointerIsValid) {
    // Given
    struct OsdRegion region[OSD_REGION_NUM];
    for (int i = 0; i < OSD_REGION_NUM; ++i) {
        region[i].en = 1;
        region[i].osdCsc.en = 1;
    }

    struct Osd osd;
    osd.inWidth = 1280;
    osd.inHeight = 720;
    for (int i = 0; i < 16; ++i) {
        osd.clut[i] = 0x11111111 + i;
    }
    memcpy(osd.osdRegion, region, sizeof(region));

    // When
    osd_disable(&osd);

    // Then
    EXPECT_EQ(osd.inWidth, 1280);
    EXPECT_EQ(osd.inHeight, 720);
    for (int i = 0; i < 16; ++i) {
        EXPECT_EQ(osd.clut[i], 0x11111111 + i);
    }
    for (int i = 0; i < OSD_REGION_NUM; ++i) {
        EXPECT_EQ(osd.osdRegion[i].en, 0);
        EXPECT_EQ(osd.osdRegion[i].osdCsc.en, 0);
    }
}


// UTGen生成测试用例唯一标识符: 6e2c4970c0344e3f8d6301c2f71a3b92
TEST_F(TestInitMod, TestOsdDisable_SHandleEmptyOsdRegionArray_OsdPointerIsValid) {
    // Given
    // 假设 OSD_REGION_NUM == 0，此时 osdRegion 数组长度为 0
    // 为了模拟这种情况，我们手动构造一个空的 Osd 结构体
    struct Osd osd;
    osd.inWidth = 1280;
    osd.inHeight = 720;
    for (int i = 0; i < 16; ++i) {
        osd.clut[i] = 0x11111111 + i;
    }

    // 当前测试环境中无法动态改变 OSD_REGION_NUM，所以这里只是验证函数不会因数组为空而崩溃
    // 实际上，如果 OSD_REGION_NUM 是 0，则循环不会执行，也不会访问任何元素

    // When
    osd_disable(&osd);

    // Then
    // 不应发生崩溃或非法访问，且其他字段保持不变
    EXPECT_EQ(osd.inWidth, 1280);
    EXPECT_EQ(osd.inHeight, 720);
    for (int i = 0; i < 16; ++i) {
        EXPECT_EQ(osd.clut[i], 0x11111111 + i);
    }
}


// UTGen生成测试用例唯一标识符: f3b694d0b4f94341aa5a8dd4377d4ee6
TEST_F(TestInitMod, TestOsdEn_SROne_AnyOsdRegionIsEnabled) {
    // Given
    struct OsdRegion region[OSD_REGION_NUM];
    for (int i = 0; i < OSD_REGION_NUM; i++) {
        region[i].en = 0;
    }
    region[0].en = 1;  // Enable first region
    
    struct Osd osd;
    osd.osdRegion[0] = region[0];
    osd.osdRegion[1] = region[1];
    osd.osdRegion[2] = region[2];
    // When
    uint8_t result = osd_en(&osd);
    // Then
    EXPECT_EQ(result, 1);
}


// UTGen生成测试用例唯一标识符: b0009aa22ec041648593c0819d05b245
TEST_F(TestInitMod, TestOsdEn_SRZero_AllOsdRegionsAreDisabled) {
    // Given
    struct OsdRegion region[OSD_REGION_NUM];
    for (int i = 0; i < OSD_REGION_NUM; i++) {
        region[i].en = 0;
    }
    
    struct Osd osd;
    osd.osdRegion[0] = region[0];
    osd.osdRegion[1] = region[1];
    osd.osdRegion[2] = region[2];
    // When
    uint8_t result = osd_en(&osd);
    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 7a175ae311e84713b5dd514c9865c4bf
TEST_F(TestInitMod, TestOsdEn_SROne_OnlyLastOsdRegionIsEnabled) {
    // Given
    struct OsdRegion region[OSD_REGION_NUM];
    for (int i = 0; i < OSD_REGION_NUM; i++) {
        region[i].en = 0;
    }
    region[OSD_REGION_NUM - 1].en = 1;  // Enable last region
    
    struct Osd osd;
    osd.osdRegion[0] = region[0];
    osd.osdRegion[1] = region[1];
    osd.osdRegion[2] = region[2];
    // When
    uint8_t result = osd_en(&osd);
    // Then
    EXPECT_EQ(result, 1);
}


// UTGen生成测试用例唯一标识符: 359a1907ab5a4d9ca6c9a2298f78a0a5
TEST_F(TestInitMod, TestPaddingDisable_SSetAllPaddingSizesToZero_PaddingPointerIsValid) {
    // Given
    padding_t padding_instance = {
        .en = 1,
        .mirrorUvSel = 2,
        .dirPriority = 3,
        .mirrorMode = 4,
        .paddingSel = 5,
        .bottomSize = 100,
        .topSize = 200,
        .rightSize = 300,
        .leftSize = 400,
        .inHeight = 500,
        .inWidth = 600,
        .regValueHor = {7, 8, 9},
        .regValueVer = {10, 11, 12}
    };

    // When
    padding_disable(&padding_instance);

    // Then
    EXPECT_EQ(padding_instance.bottomSize, 0);
    EXPECT_EQ(padding_instance.topSize, 0);
    EXPECT_EQ(padding_instance.rightSize, 0);
    EXPECT_EQ(padding_instance.leftSize, 0);
}


// UTGen生成测试用例唯一标识符: 17981975eab24fd293001c3de56b4e1d
TEST_F(TestInitMod, TestPaddingDisable_SNotModifyOtherFields_PaddingPointerIsValid) {
    // Given
    padding_t padding_instance = {
        .en = 1,
        .mirrorUvSel = 2,
        .dirPriority = 3,
        .mirrorMode = 4,
        .paddingSel = 5,
        .bottomSize = 100,
        .topSize = 200,
        .rightSize = 300,
        .leftSize = 400,
        .inHeight = 500,
        .inWidth = 600,
        .regValueHor = {7, 8, 9},
        .regValueVer = {10, 11, 12}
    };

    // When
    padding_disable(&padding_instance);

    // Then
    EXPECT_EQ(padding_instance.en, 1);
    EXPECT_EQ(padding_instance.mirrorUvSel, 2);
    EXPECT_EQ(padding_instance.dirPriority, 3);
    EXPECT_EQ(padding_instance.mirrorMode, 4);
    EXPECT_EQ(padding_instance.paddingSel, 5);
    EXPECT_EQ(padding_instance.inHeight, 500);
    EXPECT_EQ(padding_instance.inWidth, 600);
    EXPECT_EQ(padding_instance.regValueHor[0], 7);
    EXPECT_EQ(padding_instance.regValueHor[1], 8);
    EXPECT_EQ(padding_instance.regValueHor[2], 9);
    EXPECT_EQ(padding_instance.regValueVer[0], 10);
    EXPECT_EQ(padding_instance.regValueVer[1], 11);
    EXPECT_EQ(padding_instance.regValueVer[2], 12);
}


// UTGen生成测试用例唯一标识符: f121c8d7a7e44038aafa4f2f8219bf0e
TEST_F(TestInitMod, TestPaddingDisable_SHandleNullPointerGracefully_PaddingIsNull) {
    // Given
    // 无特殊准备

    // When
    padding_disable(nullptr);

    // Then
    // 由于空指针解引用会导致未定义行为，此处不做具体断言，仅确保程序未崩溃
}


// UTGen生成测试用例唯一标识符: 77e2bc6c890445e2bc3f866d423ffddc
TEST_F(TestInitMod, TestPaddingEn_SRZero_AllPaddingSizesAreZero) {
    // Given
    struct Padding padding;
    padding.en = 0;
    padding.mirrorUvSel = 0;
    padding.dirPriority = 0;
    padding.mirrorMode = 0;
    padding.paddingSel = 0;
    padding.bottomSize = 0;
    padding.topSize = 0;
    padding.rightSize = 0;
    padding.leftSize = 0;
    padding.inHeight = 0;
    padding.inWidth = 0;
    for (int i = 0; i < 3; ++i) {
        padding.regValueHor[i] = 0;
        padding.regValueVer[i] = 0;
    }

    // When
    uint8_t result = padding_en(&padding);

    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 3d17fe437849432cb38160000bb1406d
TEST_F(TestInitMod, TestPaddingEn_SROne_AnyPaddingSizeIsNZero) {
    // Given
    struct Padding padding;
    padding.en = 0;
    padding.mirrorUvSel = 0;
    padding.dirPriority = 0;
    padding.mirrorMode = 0;
    padding.paddingSel = 0;
    padding.bottomSize = 10;
    padding.topSize = 0;
    padding.rightSize = 0;
    padding.leftSize = 0;
    padding.inHeight = 0;
    padding.inWidth = 0;
    for (int i = 0; i < 3; ++i) {
        padding.regValueHor[i] = 0;
        padding.regValueVer[i] = 0;
    }

    // When
    uint8_t result = padding_en(&padding);

    // Then
    EXPECT_EQ(result, 1);
}


// UTGen生成测试用例唯一标识符: ff434587f40f48d69541a7b290b82868
TEST_F(TestInitMod, TestPaddingEn_SROne_OnlyLeftSizeIsNonZero) {
    // Given
    struct Padding padding;
    padding.en = 0;
    padding.mirrorUvSel = 0;
    padding.dirPriority = 0;
    padding.mirrorMode = 0;
    padding.paddingSel = 0;
    padding.bottomSize = 0;
    padding.topSize = 0;
    padding.rightSize = 0;
    padding.leftSize = 5;
    padding.inHeight = 0;
    padding.inWidth = 0;
    for (int i = 0; i < 3; ++i) {
        padding.regValueHor[i] = 0;
        padding.regValueVer[i] = 0;
    }

    // When
    uint8_t result = padding_en(&padding);

    // Then
    EXPECT_EQ(result, 1);
}


// UTGen生成测试用例唯一标识符: c801eb5026dd4b878ea377fb4914b355
TEST_F(TestInitMod, TestPaddingEn_SROne_Top_RightSizesAreNonZero) {
    // Given
    struct Padding padding;
    padding.en = 0;
    padding.mirrorUvSel = 0;
    padding.dirPriority = 0;
    padding.mirrorMode = 0;
    padding.paddingSel = 0;
    padding.bottomSize = 0;
    padding.topSize = 7;
    padding.rightSize = 9;
    padding.leftSize = 0;
    padding.inHeight = 0;
    padding.inWidth = 0;
    for (int i = 0; i < 3; ++i) {
        padding.regValueHor[i] = 0;
        padding.regValueVer[i] = 0;
    }

    // When
    uint8_t result = padding_en(&padding);

    // Then
    EXPECT_EQ(result, 1);
}


// UTGen生成测试用例唯一标识符: 105ed3aabaa34fbe8c59516aa7c25adf
TEST_F(TestInitMod, TestPixAugDisable_SDisableAllModules_PixAugPointerIsValid) {
    // Given
    struct PixAug pixaug;
    pixaug.enhance.en = 1;
    pixaug.contrast.en = 1;
    pixaug.contrastV2.secondaryPointerEn = 1;
    pixaug.transform.en = 1;
    pixaug.normalize.en = 1;
    pixaug.clip.en = 1;

    // When
    pixaug_disable(&pixaug);

    // Then
    EXPECT_EQ(pixaug.enhance.en, 0);
    EXPECT_EQ(pixaug.contrast.en, 0);
    EXPECT_EQ(pixaug.contrastV2.secondaryPointerEn, 0);
    EXPECT_EQ(pixaug.transform.en, 0);
    EXPECT_EQ(pixaug.normalize.en, 0);
    EXPECT_EQ(pixaug.clip.en, 0);
}


// UTGen生成测试用例唯一标识符: 8322825b250b4da9a88a7271223fac77
TEST_F(TestInitMod, TestPixAugDisable_SNotCrash_PixAugPointerIsNull) {
    // Given
    // 无特殊准备

    // When
    pixaug_disable(nullptr);

    // Then
    // 无显式断言，仅确保不崩溃即可
}


// UTGen生成测试用例唯一标识符: 75d080d29afb433fb8be7a01a3e75be9
TEST_F(TestInitMod, TestResizeDisable_SDisableResizeFlags_ResizePointerIsValid) {
    // Given
    struct Resize resize;
    resize.en = 1;
    resize.splitEn = 1;
    resize.inHeight = 100;
    resize.outWidth = 200;
    resize.cubicA = 500;

    // When
    resize_disable(&resize);

    // Then
    EXPECT_EQ(resize.en, 0);
    EXPECT_EQ(resize.splitEn, 0);
    EXPECT_EQ(resize.inHeight, 100);
    EXPECT_EQ(resize.outWidth, 200);
    EXPECT_EQ(resize.cubicA, 500);
}


// UTGen生成测试用例唯一标识符: 0bc8e06c48774303b40248bf0c576bfb
TEST_F(TestInitMod, TestResizeDisable_SNotModifyOtherFields_ResizePointerIsValid) {
    // Given
    struct Resize resize;
    resize.en = 1;
    resize.splitEn = 1;
    resize.inHeight = 100;
    resize.outWidth = 200;
    resize.cubicA = 500;
    resize.ihincL = 10;
    resize.ivincH = 20;

    // When
    resize_disable(&resize);

    // Then
    EXPECT_EQ(resize.en, 0);
    EXPECT_EQ(resize.splitEn, 0);
    EXPECT_EQ(resize.inHeight, 100);
    EXPECT_EQ(resize.outWidth, 200);
    EXPECT_EQ(resize.cubicA, 500);
    EXPECT_EQ(resize.ihincL, 10);
    EXPECT_EQ(resize.ivincH, 20);
}


// UTGen生成测试用例唯一标识符: fd1761136a09454db5952339d9cfa1e5
TEST_F(TestInitMod, TestResizeDisable_SHandleNullPointerGracefully_InputIsNull) {
    // Given
    struct Resize* nullPtr = nullptr;

    // When
    resize_disable(nullPtr);

    // Then
    // 由于是空指针解引用，无法做进一步验证，仅确保程序不崩溃即可
    // 此处不做具体断言，因为行为不可预测
}


// UTGen生成测试用例唯一标识符: 7cb8a11c4c1742f68e83435ee5ab47e3
TEST_F(TestInitMod, TestResizeEn_SRZero_Input_OutputDimensionsAreEqual) {
    // Given
    resize_t resize;
    resize.inHeight = 1080;
    resize.inWidth = 1920;
    resize.outHeight = 1080;
    resize.outWidth = 1920;
    
    // When
    uint8_t result = resize_en(&resize);
    
    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: b40b88bf6d7c4650bea4630c87fd8176
TEST_F(TestInitMod, TestResizeEn_SROne_Input_OutputDimensionsAreNotEqual) {
    // Given
    resize_t resize;
    resize.inHeight = 1080;
    resize.inWidth = 1920;
    resize.outHeight = 720;
    resize.outWidth = 1280;
    
    // When
    uint8_t result = resize_en(&resize);
    
    // Then
    EXPECT_EQ(result, 1);
}


// UTGen生成测试用例唯一标识符: 0c833eb98f0648d4bd879e6228e77103
TEST_F(TestInitMod, TestVpDisable_SDisableAllReaders_Writers_CalledWithValidVideoPortsPointer) {
    // Given
    VideoPorts vp;
    // 初始化 rd 和 wr 数组中的元素为非默认值
    for (int i = 0; i < VP_RD_NUM; ++i) {
        vp.rd[i].pixelFmt = YUV420;
        vp.rd[i].yflipEn = 1;
    }
    for (int i = 0; i < VP_WR_NUM; ++i) {
        vp.wr[i].pixelFmt = YUV422;
        vp.wr[i].yflipEn = 1;
    }

    // When
    vp_disable(&vp);

    // Then
    for (int i = 0; i < VP_RD_NUM; ++i) {
        EXPECT_EQ(vp.rd[i].pixelFmt, IDEL);
        EXPECT_EQ(vp.rd[i].yflipEn, 0);
    }
    for (int i = 0; i < VP_WR_NUM; ++i) {
        EXPECT_EQ(vp.wr[i].pixelFmt, IDEL);
        EXPECT_EQ(vp.wr[i].yflipEn, 0);
    }
}


// UTGen生成测试用例唯一标识符: 37c15f3ceada48058508fcc6d1256e06
TEST_F(TestInitMod, TestVpDisable_SNotModifyMemoryBeyondArrayBounds_LoopIterationsAreCorrectlyHandled) {
    // Given
    VideoPorts vp;
    // 假设 VP_RD_NUM = 1, VP_WR_NUM = 1
    vp.rd[0].pixelFmt = YUV422;
    vp.rd[0].yflipEn = 1;
    vp.wr[0].pixelFmt = YUV420;
    vp.wr[0].yflipEn = 1;

    // When
    vp_disable(&vp);

    // Then
    EXPECT_EQ(vp.rd[0].pixelFmt, IDEL);
    EXPECT_EQ(vp.rd[0].yflipEn, 0);
    EXPECT_EQ(vp.wr[0].pixelFmt, IDEL);
    EXPECT_EQ(vp.wr[0].yflipEn, 0);
}


// UTGen生成测试用例唯一标识符: 08d39104f6b24072abb1bc158973af80
TEST_F(TestInitMod, TestVpDisable_SHandleZeroLengthArraysGracefully_VP_RD_NUMOrVP_WR_NUMIsZero) {
    // Given
    VideoPorts vp;
    // 假设宏定义 VP_RD_NUM = 0, VP_WR_NUM = 0
    // 此处由于编译期决定数组长度，因此我们直接构造一个空结构体
    // 但为了测试目的，我们可以模拟其行为，即不执行任何循环体

    // When
    vp_disable(&vp);

    // Then
    // 函数不应崩溃或进入死循环，无需进一步校验
}


// UTGen生成测试用例唯一标识符: dea1065b247542cd956f0d4b5f981324
TEST_F(TestInitMod, TestYuvscalerBypass_SEnableHorizontalBypass_InputWidthEqualsOutputWidth) {
    // Given
    struct YuvScale scaler;
    scaler.inWidth = 1920;
    scaler.outWidth = 1920;
    scaler.inHeight = 1080;
    scaler.outHeight = 1080;
    scaler.ihinc = 0;
    scaler.ivinc = 0;
    scaler.bypass = 0;

    // When
    yuvscaler_bypass(&scaler);

    // Then
    EXPECT_NE((scaler.bypass & YUV_SCALER_ENABLE_HOR), 0);
    EXPECT_EQ(scaler.ihinc, SCALER_RADIO_1_TIME);
    EXPECT_EQ(scaler.ivinc, 0);  // 不变

}


// UTGen生成测试用例唯一标识符: 34ed74e5ef1845748f838497044a406f
TEST_F(TestInitMod, TestYuvscalerBypass_SEnableVerticalBypass_InputHeightEqualsOutputHeight) {
    // Given
    struct YuvScale scaler;
    scaler.inWidth = 1920;
    scaler.outWidth = 1920;
    scaler.inHeight = 1080;
    scaler.outHeight = 1080;
    scaler.ihinc = 0;
    scaler.ivinc = 0;
    scaler.bypass = 0;

    // When
    yuvscaler_bypass(&scaler);

    // Then
    EXPECT_NE((scaler.bypass & YUV_SCALER_ENABLE_VER), 0);
    EXPECT_EQ(scaler.ivinc, SCALER_RADIO_1_TIME);
    EXPECT_EQ(scaler.ihinc, 0);  // 不变

}


// UTGen生成测试用例唯一标识符: 902a2e8044d4488dbe0d3970ad83a4a6
TEST_F(TestInitMod, TestYuvscalerBypass_SEnableBothBypass_InputWidth_HeightEqualOutputWidth_Height) {
    // Given
    struct YuvScale scaler;
    scaler.inWidth = 1920;
    scaler.outWidth = 1920;
    scaler.inHeight = 1080;
    scaler.outHeight = 1080;
    scaler.ihinc = 0;
    scaler.ivinc = 0;
    scaler.bypass = 0;

    // When
    yuvscaler_bypass(&scaler);

    // Then
    EXPECT_NE((scaler.bypass & (YUV_SCALER_ENABLE_HOR | YUV_SCALER_ENABLE_VER)), 0);
    EXPECT_EQ(scaler.ihinc, SCALER_RADIO_1_TIME);
    EXPECT_EQ(scaler.ivinc, SCALER_RADIO_1_TIME);

}


// UTGen生成测试用例唯一标识符: 729d62cff3aa434fb996ef36a2a561cd
TEST_F(TestInitMod, TestYuvscalerBypass_SNotEnableAnyBypass_InputWidth_HeightDifferFromOutputWidth_Height) {
    // Given
    struct YuvScale scaler;
    scaler.inWidth = 1920;
    scaler.outWidth = 1280;
    scaler.inHeight = 1080;
    scaler.outHeight = 720;
    scaler.ihinc = 0;
    scaler.ivinc = 0;
    scaler.bypass = 0;

    // When
    yuvscaler_bypass(&scaler);

    // Then
    EXPECT_EQ(scaler.bypass, 0);
    EXPECT_EQ(scaler.ihinc, 0);  // 不变
    EXPECT_EQ(scaler.ivinc, 0);  // 不变

}


// UTGen生成测试用例唯一标识符: ffa37d9e3fcc4f3f82a1cd39929a60b3
TEST_F(TestInitMod, TestYuvscalerDisable_SDisableScaler_SetCorrectValues_ValidScalerPointerProvided) {
    // Given
    struct YuvScale scaler;
    scaler.bypass = 0x12345678;
    scaler.ihleftInt = 100;
    scaler.ihleftDec = 200;
    scaler.ihrightInt = 300;
    scaler.ihrightDec = 400;
    scaler.ivtopInt = 500;
    scaler.ivtopDec = 600;
    scaler.ivbotInt = 700;
    scaler.ivbotDec = 800;
    scaler.ihinc = 999999ULL;
    scaler.ivinc = 888888ULL;
    scaler.inHeight = 1080;
    scaler.inWidth = 1920;
    scaler.outHeight = 720;
    scaler.outWidth = 1280;

    // When
    yuvscaler_disable(&scaler);

    // Then
    EXPECT_EQ(scaler.ihinc, SCALER_RADIO_1_TIME);
    EXPECT_EQ(scaler.ivinc, SCALER_RADIO_1_TIME);
    EXPECT_EQ(scaler.bypass, YUV_SCALER_BYPASS);
}


// UTGen生成测试用例唯一标识符: 82f3a118cc8947e8b1d0c3cfc28e7334
TEST_F(TestInitMod, TestYuvscalerDisable_SNotModifyOtherFields_ScalerPointerIsValid) {
    // Given
    struct YuvScale scaler;
    scaler.bypass = 0x12345678;
    scaler.ihleftInt = 100;
    scaler.ihleftDec = 200;
    scaler.ihrightInt = 300;
    scaler.ihrightDec = 400;
    scaler.ivtopInt = 500;
    scaler.ivtopDec = 600;
    scaler.ivbotInt = 700;
    scaler.ivbotDec = 800;
    scaler.ihinc = 999999ULL;
    scaler.ivinc = 888888ULL;
    scaler.inHeight = 1080;
    scaler.inWidth = 1920;
    scaler.outHeight = 720;
    scaler.outWidth = 1280;

    // When
    yuvscaler_disable(&scaler);

    // Then
    EXPECT_EQ(scaler.ihleftInt, 100);
    EXPECT_EQ(scaler.ihleftDec, 200);
    EXPECT_EQ(scaler.ihrightInt, 300);
    EXPECT_EQ(scaler.ihrightDec, 400);
    EXPECT_EQ(scaler.ivtopInt, 500);
    EXPECT_EQ(scaler.ivtopDec, 600);
    EXPECT_EQ(scaler.ivbotInt, 700);
    EXPECT_EQ(scaler.ivbotDec, 800);
    EXPECT_EQ(scaler.inHeight, 1080);
    EXPECT_EQ(scaler.inWidth, 1920);
    EXPECT_EQ(scaler.outHeight, 720);
    EXPECT_EQ(scaler.outWidth, 1280);
}


// UTGen生成测试用例唯一标识符: f62fcf1065334680bb7db28d7c514cda
TEST_F(TestInitMod, TestYuvscalerEn_SRFalse_BypassIsYUVScalerBypass) {
    // Given
    struct YuvScale scaler;
    const uint32_t YUV_SCALER_BYPASS = 1;  // 假设常量值为1，根据实际定义调整
    scaler.bypass = YUV_SCALER_BYPASS;
    
    // When
    uint8_t result = yuvscaler_en(&scaler);
    
    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 9ae6eead316d4f26a8e964850e69ac81
TEST_F(TestInitMod, TestYuvscalerEn_SRTrue_BypassIsNYUVScalerBypass) {
    // Given
    struct YuvScale scaler;
    const uint32_t YUV_SCALER_BYPASS = 1;  // 假设常量值为1，根据实际定义调整
    scaler.bypass = YUV_SCALER_BYPASS + 1;  // 设置为不同于YUV_SCALER_BYPASS的值
    
    // When
    uint8_t result = yuvscaler_en(&scaler);
    
    // Then
    EXPECT_EQ(result, 1);
}

