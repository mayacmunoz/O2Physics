// Copyright 2019-2020 CERN and copyright holders of ALICE O2.
// See https://alice-o2.web.cern.ch/copyright for details of the copyright holders.
// All rights not expressly granted are reserved.
//
// This software is distributed under the terms of the GNU General Public
// License v3 (GPL Version 3), copied verbatim in the file "COPYING".
//
// In applying this license CERN does not waive the privileges and immunities
// granted to it by virtue of its status as an Intergovernmental Organization
// or submit itself to any jurisdiction.
///
/// \brief This task is an empty skeleton that fills a simple eta histogram.
///        it is meant to be a blank page for further developments.
/// \author everyone

#include "Framework/runDataProcessing.h"
#include "Framework/AnalysisDataModel.h"
#include "Framework/AnalysisTask.h"
#include "Common/DataModel/TrackSelectionTables.h"
#include "Framework/ASoAHelpers.h"

#include <fstream>
#include <iostream>
#include <vector>

using namespace o2;
using namespace o2::framework;
using namespace o2::framework::expressions;

using muonTracks = soa::Join<aod::FwdTracks, aod::FwdTracksDCA, aod::McFwdTrackLabels >;

// output textfile for muon tracks
std::ofstream muonTracksOut("muontracks_10AO2Ds.txt");

struct myExampleTask {
    // Histogram registry: an object to hold your histograms
    HistogramRegistry histos{"histos", {}, OutputObjHandlingPolicy::AnalysisObject};

    // store id of selected tracks to account for ambiguous tracks
  std::vector<int64_t> selectedTracksID;
  void init(InitContext const&)
  {
      // define axes you want to use
      const AxisSpec axisCounter{1, 0, +1, ""};
      const AxisSpec axisEta{10, -4.0, -2.5, "#eta"};
      const AxisSpec axisPt{10, 0.0, +20.0, "p_{T} (GeV/c)"};

      // create histograms
      histos.add("eventCounterReco", "eventCounterReco", kTH1F, {axisCounter});
      histos.add("muPtHistReco", "muPtHistReco", kTH1F, {axisPt});
      histos.add("muPtHistRecoD", "muPtHistRecoD", kTH1F, {axisPt});

      // set textfile header
      muonTracksOut << "ID, eta, pt, p, phi, motherPDG, nClusters, tracktype, muabsEnd, musignPt, pDca, chi2, chi2MatchMCHMID, chi2MatchMCHMFT, muTrackTime, muTimeRes, isPrompt, muDCAx, muDCAy\n";

  }
    
 

  //void processReco(aod::Collision const& collision, muonTracks const& tracks, aod::McParticles const&)
    void process(muonTracks const& tracks, aod::McParticles const&)
    {
        //std::cout <<"-----process started-------" << std::endl;
      selectedTracksID.clear();
      histos.fill(HIST("eventCounterReco"), 0.5);
      for (auto& track : tracks) {
        if (track.has_mcParticle()) {
          auto mcParticle = track.mcParticle();
          // auto statusCode = mcParticle.getGenStatusCode();
          if (abs(mcParticle.pdgCode()) == 13) {
            auto muID = mcParticle.globalIndex();
            auto muEta = mcParticle.eta();
            if (muEta >= -4.0 && muEta <= -2.5)
              histos.fill(HIST("muPtHistReco"), mcParticle.pt()); // forward eta region

            // check if duplicate (ambiguous track)
            int occuranceCount = count(selectedTracksID.begin(), selectedTracksID.end(), muID);

            // write to textfile
            auto muRecoEta = track.eta();
            auto muRecoPt = track.pt();
            auto muRecoP = track.p();
            auto muRecoPhi = track.phi();
            auto muCluster = track.nClusters();
            auto muTrackType = track.trackType();
            auto muDCA = track.pDca();
            auto muabsEnd = track.rAtAbsorberEnd();
            auto musignPt = track.signed1Pt();
            auto muChi2 = track.chi2();
            auto muChi2MCHMID = track.chi2MatchMCHMID();
            auto muChi2MCHMFT = track.chi2MatchMCHMFT();
            auto muTrackTime = track.trackTime();
            auto muTimeRes = track.trackTimeRes();
            auto muDCAx = track.fwdDcaX();
            auto muDCAy = track.fwdDcaY();

            // look for HF mother
            auto muMother = mcParticle.mothers_first_as<aod::McParticles>();
            auto muMotherPDG = abs(muMother.pdgCode());
            auto motherStatusCode = muMother.getGenStatusCode();
            if (abs(muMotherPDG) >= 411 && abs(muMotherPDG) <= 435) { // D meson parent - can be prompt/no-prompt
              histos.fill(HIST("muPtHistRecoD"), mcParticle.pt());
            }

            // check whether is prompt HF hadron
            auto mcPart(muMother);
            auto prevMcPart(muMother);
            auto mcPartPDG = abs(mcPart.pdgCode());
            int isPrompt = 1;
            //std::cout << "==== Forward muon decay chain: mu";
            while (mcPart.has_mothers() && (abs(mcPart.getGenStatusCode()) > 80 || mcPart.getGenStatusCode() == 0)) { // print out mother chain
              std::cout << " <- " << mcPartPDG;
              prevMcPart = *(mcPart);
              mcPart = *(mcPart.mothers_first_as<aod::McParticles>());
              mcPartPDG = abs(mcPart.pdgCode());
            }
            if (div(abs(prevMcPart.pdgCode()), 100).quot != div(muMotherPDG, 100).quot)
              isPrompt = 0;
            //std::cout << "; isPrompt = " << isPrompt << std::endl;

            muonTracksOut << muID << "," << muRecoEta << "," << muRecoPt << "," << muRecoP << "," << muRecoPhi << "," << muMotherPDG << "," << std::to_string(muCluster) << "," << std::to_string(track.trackType()) << "," << muabsEnd <<"," << musignPt <<","  << muDCA << ","  << muChi2 << "," << muChi2MCHMID << "," << muChi2MCHMFT << "," << muTrackTime << "," <<  muTimeRes << "," << isPrompt << "," << muDCAx << "," << muDCAy << std::endl;
            selectedTracksID.emplace(selectedTracksID.end(), muID);
          }
        }
      }
    }
  
};

WorkflowSpec defineDataProcessing(ConfigContext const& cfgc)
{
  return WorkflowSpec{
    adaptAnalysisTask<myExampleTask>(cfgc)};
}

