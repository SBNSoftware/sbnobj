/**
 * @file   sbnobj/Common/PMT/Data/PMTBeamSignal.hh (moved from icaruscode/IcarusObj/Legacy/PMTBeamSignal.h)
 * @brief  Holds the event-by-event RWM or EW times
 * @author Matteo Vicenzi (mvicenzi@bnl.gov), Anna Heggestuen (aheggest@colostate.edu)
 * @date   March 14 2024, updated May 2025 and Dec 2026
 */

#ifndef SBNOBJ_COMMON_PMT_DATA_PMTBEAMSIGNAL_HH
#define SBNOBJ_COMMON_PMT_DATA_PMTBEAMSIGNAL_HH

// LArSoft libraries 
#include "lardataobj/RecoBase/OpHit.h"

// C/C++ standard libraries
#include <limits>
#include <string>
#include <vector>
#include <map>
#include <cstddef>

namespace sbn::timing
{

  /// Special value to denote no special channel information.
  static constexpr auto NoChannel = std::numeric_limits<unsigned int>::max();
  /// Special value to denote no time channel information.
  static constexpr double NoTime = std::numeric_limits<double>::max();
  // Special value to denote no sample information.
  static constexpr std::size_t NoSample = 0;
  /// Special value to denote an unknown board phase.
  static constexpr int NoPhase = -99;

  /**
   * @brief Beam time as seen by a PMT readout board.
   *
   * This could either be an early warning (EW) or a resistive wall monitor (RWM) time.
   * These signals are delivered via fibers and digitized in special PMT channels.
   *
   * Both the time in @ref DetectorClocksElectronicsTime "electronics time scale"
   * and the time relative to the hardware trigger are included.
   *
   * The signal information is the same for all the PMT channels of a crate:
   *  * `sample`: start of the signal found in the special channel waveform;
   *  * `rawTime`: the time that sample converts to, including the
   *    waveform timestamp and its trigger correction;
   *  * `tickPhase`: phase of the board that recorded the signal (board C for
   *    RWM, board B for EW), from the optional phase filtering;
   *  * `absTime`, `relTime`: final time, after phase filtering.
   * The board phase shift (`boardTimeShift`) refers instead to the board
   * reading each PMT channel.
   *
   * The information in this object may be missing: its validity should
   * always be checked in advance with `isValid()`.
   */

  struct PMTBeamSignal
  {

    /// Special channel this time was extracted from.
    /// These are defined in `CAEN_V1730_setup_icarus.fcl`.
    unsigned int specialChannel = NoChannel;

    /// Board on which the special channel is on (e.g: WW-TOP-A).
    /// Should match the same format as `icarusDB::PMTChannelInfo_t::digitizerLabel`.
    std::string digitizerLabel = "";

    /// Crate this time applies to (e.g.: WW-TOP).
    /// Corresponds to the first part of `digitizerLabel`.
    std::string crate = "";

    /// Sample within the waveform where the reference signal is found.
    double sample = NoSample;

    /// Time the signal `sample` converts to, in electronics time [us]:
    /// waveform timestamp plus its trigger correction, before phase filtering.
    /// `NoTime` if no signal was found.
    double rawTime = NoTime;

    /// Phase of the board that recorded the signal [ticks of 8 ns]:
    /// `absTime = rawTime - tickPhase * 8 ns`. `NoPhase` if not determined
    /// (phase filtering disabled, signal missing or not a whole number of ticks).
    int tickPhase = NoPhase;

    /// Final signal time in electronics time [us], after phase filtering
    /// (for a missing signal, possibly the time from the other crates).
    double absTime = NoTime;

    /// Final signal time relative to the trigger time [us] (see `absTime`).
    double relTime = NoTime;

    /// Phase shift of the board reading the PMT channel this object is
    /// associated with, in this event [us]: to be used by `icarus::OpHitTimingCorrection`
    /// do not subtract it again. `0` if the phase is not known or phase filtering
    /// is disabled.
    double boardTimeShift = 0.;

    /// Returns whether the time is valid.
    bool isValid() const { return (relTime != NoTime); }
  };

  // HELPER FUNCTIONS FOR CAF FILLING

  /**
   * @brief Keeps track of the first optical hit (by start + rise time) in each channel.
   * @param hit the hit to consider
   * @param risemap map channel -> start + rise time [us] of the first hit so far
   */
  void SelectFirstOpHitByTime(const recob::OpHit* const hit, 
                              std::map<int, double> &risemap);

  /// Returns the wall of a PMT channel: 
  // `0` for the east wall,
  // `1` for the west wall of each cryostat.
  int getSideByChannel(const int channel);

  /**
   * @brief Returns the flash time relative to the beam signal time [us].
   * @param risemap map channel -> time of the first hit [us] (start + rise),
   *                relative to the trigger time, from corrected hits
   * @param RWMTimes beam signal times for all PMT channels
   * @return average of the first hit on each wall, `NoTime` if not available
   */
  double getFlashBunchTime(std::map<int, double> const& risemap,
                           std::vector<PMTBeamSignal> const& RWMTimes);

} // namespace sbn::timing

#endif // SBNOBJ_COMMON_PMT_DATA_PMTBEAMSIGNAL_HH