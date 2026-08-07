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

    // Given: a layer whose dataspace transfer function is HLG (Camera's measured preview
    // dataspace, DATASPACE_DISPLAY_P3_HLG).
    layer->setDataspace(static_cast<ui::Dataspace>(168427520));

    // When: setExtendedRangeBrightness is asked for a non-1.0 currentBufferRatio, the way
    // Camera's PreviewHDRControl feeds min(display.getHdrSdrRatio(), ceiling).
    layer->setExtendedRangeBrightness(5.0f, 8.0f);

    // Then: currentBufferRatio must be clamped to 1.0f per SurfaceControl.java's documented
    // contract for self-describing transfer functions; desiredRatio is untouched.
    EXPECT_FLOAT_EQ(1.0f, layer->getDrawingState().currentHdrSdrRatio);
    EXPECT_FLOAT_EQ(8.0f, layer->getDrawingState().desiredHdrSdrRatio);
}

TEST_F(SetExtendedRangeBrightnessTest, ClampsPqLayerCurrentRatioToOne) {
    BufferStateLayerFactory factory;
    sp<Layer> layer = factory.createLayer(mFlinger);

    // Given: a layer whose dataspace transfer function is PQ (ST2084), e.g. BT2020_PQ.
    layer->setDataspace(static_cast<ui::Dataspace>(163971072));

    // When / Then: same clamp applies.
    layer->setExtendedRangeBrightness(3.5f, 8.0f);
    EXPECT_FLOAT_EQ(1.0f, layer->getDrawingState().currentHdrSdrRatio);
}

TEST_F(SetExtendedRangeBrightnessTest, LeavesNonSelfDescribingLayerRatioUntouched) {
    BufferStateLayerFactory factory;
    sp<Layer> layer = factory.createLayer(mFlinger);

    // Given: an extended-range layer with a non-self-describing transfer function (scRGB
    // linear, ADATASPACE_SCRGB_LINEAR), which legitimately relies on currentBufferRatio for
    // its boost.
    layer->setDataspace(static_cast<ui::Dataspace>(406913024));

    // When / Then: the ratio passes through unchanged -- the clamp is dataspace-scoped, not
    // a blanket suppression, and is not scoped to any calling package.
    layer->setExtendedRangeBrightness(2.0f, 2.0f);
    EXPECT_FLOAT_EQ(2.0f, layer->getDrawingState().currentHdrSdrRatio);
}

} // namespace android
