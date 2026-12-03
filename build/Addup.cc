#include "DrawArea.hh"

void Addup() {
	TFile *file = new TFile("output.root", "READ");
	TTree *tree = (TTree*) file -> Get("eventtree");

	int eID;
	double npe;
	double zpos;
	int num;
	int hits;

	tree -> SetBranchAddress("eid", &eID);
	tree -> SetBranchAddress("npe", &npe);
	tree -> SetBranchAddress("zpos", &zpos);
	tree -> SetBranchAddress("num", &num);
	tree -> SetBranchAddress("hits", &hits);
	int entNum = tree -> GetEntries();

	double distList[14] = {0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0.};
	double entList[14] = {0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0.};
	double npeList[14] = {0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0.};
	double hitList[14] = {0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0.};
	double reflist[14] = {650., 550., 450., 350., 250., 150., 50., -50., -150., -250., -350., -450., -550., -650.};

	//------------------------------------------------------------------------------------------
	//Applying cut to data
	//------------------------------------------------------------------------------------------
	double cutList[14] = {0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0.};
	TH1F *h[14];
	for (int n = 0; n < 14; n++) h[n] = new TH1F(Form("h_%d", n), Form("h_%d", n), 80, 0, 80);

	for (int i = 0; i < entNum; i++) {
		tree -> GetEntry(i);

		for (int n = 0; n < 14; n++) {
            if (zpos == reflist[n]) h[n] -> Fill(hits);
        }
	}

	for (int n = 0; n < 14; n++) {
		TSpectrum *s = new TSpectrum(2);
		s -> Search(h[n], 2, "goff", 0.5);

		double_t *PeakPosList = s -> GetPositionX();
		double peakPos = PeakPosList[s -> GetNPeaks() - 1];
		
		h[n] -> Fit("gaus", "Q0", "", peakPos - 15, peakPos + 15);
		TF1 *f = h[n] -> GetFunction("gaus");

		double mu = f -> GetParameter(1);
        double sigma = f -> GetParameter(2);

		//mu - 3*sigma is considered as the endpoint of the Gaussian distribution.
        double cut = mu - 3*sigma;
		cutList[n] = cut;
	}

	//------------------------------------------------------------------------------------------
	//
	//------------------------------------------------------------------------------------------

	for (int i = 0; i < entNum; i++) {
		tree -> GetEntry(i);

		for (int n = 0; n < 14; n++) {
			if (zpos == reflist[n]) {
				if (hits > cutList[n]) {
					npeList[n] += npe;
					hitList[n] += hits;
					entList[n]++;
				}
			}
		}
	}

	double NPEmean[14] = {0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0.};
	double Hitmean[14] = {0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0.};
	for (int j = 0; j < 14; j++) {
		NPEmean[j] = npeList[j]/entList[j];
		Hitmean[j] = hitList[j]/entList[j];
	}

	std::cout << "\n---------------<Analysis>---------------" << std::endl;
	for (int m = 0; m < 14; m++) {
		distList[m] = 10*(m + 1); 
		std::cout << "Incidence at " << distList[m] << " cm" << std::endl;
		std::cout << "Mean Hits : " << Hitmean[m] << std::endl; 
		std::cout << "Mean NPE : " << NPEmean[m] << std::endl;
		std::cout << "Hit cut : " << cutList[m] << std::endl;
		std::cout << "# of valid entries : " << entList[m] << std::endl;
		std::cout << "----------------------------------------" << std::endl;
		delete h[m];
	}

	TCanvas* c1 = new TCanvas("c1", "c1", 1200, 800);
	gPad -> SetGrid();

	double exp[14] = {7, 5.94, 5.28, 5.14, 4.91, 4.66, 4.34, 4.24, 4.42, 4.32, 4.25, 4.3, 4.14, 4.31};
	double experr[14] = {1.77, 1.59, 1.58, 1.51, 1.5, 1.47, 1.45, 1.45, 1.32, 1.32, 1.34, 1.27, 1.34, 1.31};
/*
	TGraph *gr_exp = new TGraphErrors(14, distList, exp, nullptr, experr);
	gr_exp -> SetFillColor(96);
	gr_exp -> SetFillStyle(3002);
	gr_exp -> SetLineColor(kRed);
	gr_exp -> Draw("a3");
*/

	TGraph *gr_sim = new TGraph(14, distList, NPEmean);
	gr_sim -> SetLineColor(kBlack);
    gr_sim -> SetLineWidth(2);
	gr_sim -> SetMarkerStyle(21);
    gr_sim -> SetMarkerColor(30);
    gr_sim -> SetMarkerSize(3);	
	gr_sim -> SetMaximum(10);
	gr_sim -> SetMinimum(0);
	gr_sim -> SetTitle("Mean NPE by Beam Position;Position [cm];NPE");
	gr_sim -> Draw();

	TGraph* gr_exp = DrawArea::DrawPlot();
	gr_sim -> Draw("LP SAME"); //Redraw gr_sim to place it at the front

	TLegend *legend = new TLegend(0.5, 0.7, 0.9, 0.9);
	legend -> AddEntry(gr_exp, "Cd Calibration Experiment", "f");
	legend -> AddEntry(gr_sim, "Geant4 Simulation", "lp");
	legend -> Draw();

	//Chi-square of the plots
	double chi2 = 0.0;
	for (int i = 0; i < 14; i++) {
		double parameter = ((NPEmean[i] - exp[i])*(NPEmean[i] - exp[i]))/(experr[i]*experr[i]);
		chi2 += parameter;
	}
	const int ndf = 14;
	std::cout << "Chi2 : " << chi2 << std::endl;
	std::cout << "NDF : " << ndf << std::endl;
	std::cout << "Chi2/NDF : " << chi2/ndf << std::endl;

	//---------------------------------------------------------------------------------------
	//Compare with fastsim
	//---------------------------------------------------------------------------------------
	double fastSimResult[14] = {0.46675, 0.42582, 0.379101, 0.360847, 0.32996, 0.313308, 0.302199, 0.282492, 0.275276, 0.269259, 0.259109, 0.253999, 0.254987, 0.247273};
	double normNPE[14] = {0.0};
	for (int i = 0; i < 14; i++) normNPE[i] = NPEmean[i]/NPEmean[0]*fastSimResult[0];

	TCanvas *c2 = new TCanvas("c2", "c2", 1200, 800);
	gPad -> SetGrid();

	TGraph *gr_sim_norm = new TGraph(14, distList, normNPE);
	gr_sim_norm -> SetLineColor(kBlack);
    gr_sim_norm -> SetLineWidth(2);
	gr_sim_norm -> SetMarkerStyle(21);
    gr_sim_norm -> SetMarkerColor(30);
    gr_sim_norm -> SetMarkerSize(3);
	gr_sim_norm -> SetMaximum(0.55);
	gr_sim_norm -> SetMinimum(0);
	gr_sim_norm -> SetTitle("Source Scan by Beam Position;Position [cm];#eta [%]");
	gr_sim_norm -> Draw();

	TGraph* gr_exp_fast = DrawArea::DrawPlotForFastSim();
	gr_sim_norm -> Draw("LP SAME"); //Redraw gr_sim_norm to place it at the front

	TGraph *gr_sim_fast = new TGraph(14, distList, fastSimResult);
	gr_sim_fast -> SetLineColor(kBlack);
    gr_sim_fast -> SetLineWidth(2);
	gr_sim_fast -> SetMarkerStyle(21);
    gr_sim_fast -> SetMarkerColor(38);
    gr_sim_fast -> SetMarkerSize(3);
	gr_sim_fast -> Draw("LP SAME");

	TLegend *legend_fast = new TLegend(0.5, 0.7, 0.9, 0.9);
	legend_fast -> AddEntry(gr_exp_fast, "Cd Calibration Experiment", "f");
	legend_fast -> AddEntry(gr_sim_norm, "Geant4 Simulation", "lp");
	legend_fast -> AddEntry(gr_sim_fast, "Fast Simulation", "lp");
	legend_fast -> Draw();
}
