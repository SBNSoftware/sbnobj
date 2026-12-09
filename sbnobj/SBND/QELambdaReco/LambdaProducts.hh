/**
 * @file    sbnobj/SBND/QELambda/LambdaProducts.h
 * @brief   Data product with the reconstructed information of QE Lambda candidates (FRANS and Michel tagging).
 * @see     sbnanaobj/StandardRecord/SRQELambda.h
 * @author  Sergio Yebes (syebes@ugr.es)
 */

#ifndef SBNOBJ_SBND_LAMBDAPRODUCTS_H
#define SBNOBJ_SBND_LAMBDAPRODUCTS_H

#include <limits>

namespace qelambda {

  /**
   * @brief Reconstructed quantities for a candidate quasi-elastic (QE) Lambda.
   *
   * Collects the output of the FRANS reconstruction and the Michel electron
   * tagging of the muon candidate. Fields not filled keep their default
   * (uninitialized) value.
   *
   * Produced by `sbndcode/QELambdaAnalysis/LambdaFRANSProducer/FRANSProducer_module.cc`.
   */
  struct QELambdaReco {
    /// ID of the slice this candidate belongs to (Pandora slice ID).
    int   SliceId = -1;

    /// @name FRANS
    /// Output of the FRANS reconstruction of the Lambda decay topology.
    /// @{

    /// Number of candidate decay-vertex origins with no associated origins.
    int   FransNUnassocOrigins       = -1;
    /// Maximum, over unassociated origins, of the number of unassociated ("dirt") hits near the origin.
    int   FransNMaxDirtUnassocHits   = -1;
    /// Number of track pairs evaluated by FRANS.
    int   FransNAngles               = -1;
    /// Azimuthal angle @f$\phi@f$ of the decay plane for the fully contained configuration [rad]. -999 if not computed.
    float FransContainedPhi          = -999;
    /// Sum of signs of the Lambda decay products longitudinal momentum along z: +1 forward, -1 backward.
    int   FransPzsign                = 0;

    /// FRANS BDT variable @f$\iota@f$. -999 if not computed.
    float FransIota                  = -999;
    /// FRANS BDT variable @f$\delta@f$. -999 if not computed.
    float FransDelta                 = -999;
    /// FRANS BDT variable @f$\eta@f$. -999 if not computed.
    float FransEta                   = -999;
    /// FRANS BDT variable FitScore. -999 if not computed.
    float FransFitScore              = -999;
    /// FRANS BDT Score -999 if not computed.
    float FransScore              = -999;

    /// Pandora PFP ID of the first decay-product track (proton or pion candidate) selected by FRANS. -1 if none.
    int   FransTrack1ID              = -1;
    /// Pandora PFP ID of the second decay-product track selected by FRANS. -1 if none.
    int   FransTrack2ID              = -1;
    /// Pandora PFP ID of the primary (muon candidate) track of the slice used by FRANS. -1 if none.
    int   FransMainTrackID           = -1;
    /// @}

    /// @name Reco vertices
    /// Reconstructed vertex positions in detector coordinates [cm]. -999 if not reconstructed.
    /// @{

    /// X coordinate of the Lambda decay (hyperon) vertex [cm].
    float HyperonVtxX      = -999;
    /// Y coordinate of the Lambda decay (hyperon) vertex [cm].
    float HyperonVtxY      = -999;
    /// Z coordinate of the Lambda decay (hyperon) vertex [cm].
    float HyperonVtxZ      = -999;
    /// X coordinate of the primary interaction (lepton) vertex [cm].
    float PrimLeptonVtxX   = -999;
    /// Y coordinate of the primary interaction (lepton) vertex [cm].
    float PrimLeptonVtxY   = -999;
    /// Z coordinate of the primary interaction (lepton) vertex [cm].
    float PrimLeptonVtxZ   = -999;
    /// @}

    /// @name Michel tagging
    /// Variables used to tag a Michel electron at the end of the muon candidate.
    /// @{

    /// Number of candidate muon concatenated tracks identified by Pandora.
    int   MichelNMuonTracks  = -1;
    /// Ratio of residual sum of squares (RSS) of constant and exponential fit applied to dE/dx after muon candidate Bragg peak. -999 if not computed.
    float MichelRssRatio     = -999;
    /// 80th-percentile (Q80) of the angle between hits around Bragg peak and the muon direction [rad]. -999 if not computed.
    float MichelAngleQ80     = -999;
    /// Radius around the track end at which dQ/dx first drops below a threshold [cm]. -999 if not computed.
    float MichelDropRadius   = -999;
    /// Number of blips found near the end of the muon candidate.
    int   MichelNBlips       = -1;
    /// @}
  };

} // namespace qelambda

#endif // SBNOBJ_SBND_LAMBDAPRODUCTS_H