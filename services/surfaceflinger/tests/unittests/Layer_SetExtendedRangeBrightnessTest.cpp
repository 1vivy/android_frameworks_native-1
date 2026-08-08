/*
 * Copyright 2026 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#undef LOG_TAG
#define LOG_TAG "LibSurfaceFlingerUnittests"

#include <gtest/gtest.h>

#include "LayerTestUtils.h"

namespace android {

class SetExtendedRangeBrightnessTest : public BaseLayerTest {};

TEST_F(SetExtendedRangeBrightnessTest, ClampsHlgLayerCurrentRatioToOne) {
    BufferStateLayerFactory factory;
    sp<Layer> layer = factory.createLayer(mFlinger);
    layer->setDataspace(static_cast<ui::Dataspace>(168427520));
    layer->setExtendedRangeBrightness(5.0f, 8.0f);
    EXPECT_FLOAT_EQ(1.0f, layer->getDrawingState().currentHdrSdrRatio);
    EXPECT_FLOAT_EQ(8.0f, layer->getDrawingState().desiredHdrSdrRatio);
}

TEST_F(SetExtendedRangeBrightnessTest, ClampsPqLayerCurrentRatioToOne) {
    BufferStateLayerFactory factory;
    sp<Layer> layer = factory.createLayer(mFlinger);
    layer->setDataspace(static_cast<ui::Dataspace>(163971072));
    layer->setExtendedRangeBrightness(3.5f, 8.0f);
    EXPECT_FLOAT_EQ(1.0f, layer->getDrawingState().currentHdrSdrRatio);
    EXPECT_FLOAT_EQ(8.0f, layer->getDrawingState().desiredHdrSdrRatio);
}

TEST_F(SetExtendedRangeBrightnessTest, LeavesNonSelfDescribingLayerRatioUntouched) {
    BufferStateLayerFactory factory;
    sp<Layer> layer = factory.createLayer(mFlinger);
    layer->setDataspace(static_cast<ui::Dataspace>(406913024));
    layer->setExtendedRangeBrightness(2.0f, 2.0f);
    EXPECT_FLOAT_EQ(2.0f, layer->getDrawingState().currentHdrSdrRatio);
    EXPECT_FLOAT_EQ(2.0f, layer->getDrawingState().desiredHdrSdrRatio);
}

}
