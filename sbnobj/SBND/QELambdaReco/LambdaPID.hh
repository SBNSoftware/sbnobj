/**
 * @file    sbnobj/SBND/QELambda/LambdaPID.h
 * @brief   Data product with the second-Pandora-pass reconstruction of the Lambda decay products.
 * @see     sbnanaobj/StandardRecord/SRQELambda.h
 * @author  Sergio Yebes (syebes@ugr.es)
 */

#ifndef SBNOBJ_SBND_LAMBDAPID_H
#define SBNOBJ_SBND_LAMBDAPID_H

#include <limits>

namespace qelambda {

  /**
   * @brief Reconstructed Lambda decay vertex and proton/pion candidate kinematics
   *        from a second Pandora pass.
   *
   * The second pass prioritizes tracks with proton/pion candidate hits from
   * the Lambda decay. Fields not filled keep their default (uninitialized)
   * value of -999.
   *
   * Produced by `sbndcode/QELambdaAnalysis/LambdaPIDProducer/LambdaPID_module.cc`.
   *
   */
  struct QELambdaPID {
    /// X coordinate of the Lambda decay vertex from the second Pandora pass [cm].
    float VtxX          = -999;
    /// Y coordinate of the Lambda decay vertex from the second Pandora pass [cm].
    float VtxY          = -999;
    /// Z coordinate of the Lambda decay vertex from the second Pandora pass [cm].
    float VtxZ          = -999;
    /// Kinetic energy of the proton candidate [GeV].
    float ProtonKE      = -999;
    /// Kinetic energy of the pion candidate [GeV].
    float PionKE        = -999;
    /// X component of the proton candidate momentum [GeV/c].
    float ProtonPX      = -999;
    /// Y component of the proton candidate momentum [GeV/c].
    float ProtonPY      = -999;
    /// Z component of the proton candidate momentum [GeV/c].
    float ProtonPZ      = -999;
    /// X component of the pion candidate momentum [GeV/c].
    float PionPX        = -999;
    /// Y component of the pion candidate momentum [GeV/c].
    float PionPY        = -999;
    /// Z component of the pion candidate momentum [GeV/c].
    float PionPZ        = -999;
  };

} // namespace qelambda

#endif // SBNOBJ_SBND_LAMBDAPID_H