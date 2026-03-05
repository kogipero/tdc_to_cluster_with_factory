// Copyright 2022, Dmitry Romanov
// Subject to the terms in the LICENSE file found in the top-level directory.
//

// SPDX-License-Identifier: LGPL-3.0-or-later
// Copyright (C) 2024, Dmitry Kalinkin

#include <Evaluator/DD4hepUnits.h>
#include <JANA/JApplication.h>
#include <edm4eic/EDM4eicVersion.h>
#include <JANA/JApplicationFwd.h>
#include <JANA/Utils/JTypeInfo.h>
#include <TMath.h>
#include <edm4eic/unit_system.h>
#include <edm4hep/SimTrackerHit.h>
#include <cmath>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "algorithms/digi/SiliconChargeSharingConfig.h"
#include "extensions/jana/JOmniFactoryGeneratorT.h"
#include "factories/digi/CFDROCDigitization_factory.h"
#include "factories/digi/PulseCombiner_factory.h"
#include "factories/digi/PulseGeneration_factory.h"
#include "factories/digi/SiliconChargeSharing_factory.h"
#include "factories/digi/SiliconPulseDiscretization_factory.h"
#include "factories/digi/SiliconTrackerDigi_factory.h"
#include "factories/reco/LGADHitCalibration_factory.h"
#include "factories/tracking/LGADHitClustering_factory.h"
#include "factories/tracking/TrackerHitReconstruction_factory.h"

extern "C" {
  void InitPlugin(JApplication* app) {
    InitJANAPlugin(app);

    using namespace eicrecon;

    // time walk correction is still TBD
    app->Add(new JOmniFactoryGeneratorT<LGADHitCalibration_factory>(
      "TOFBarrelCalibratedHits_my",
      {"TOFBarrelADCTDC"},
      {"TOFBarrelCalibratedHits_my"},
      {}, app));

    app->Add(new JOmniFactoryGeneratorT<LGADHitClustering_factory>(
      "TOFBarrelClusterHits_my",
      {"TOFBarrelCalibratedHits_my"},
      {"TOFBarrelClusterHits_my"},
      {}, app));

  }
} // extern "C"