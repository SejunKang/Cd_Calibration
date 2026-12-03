#ifndef DRAWAREA_HH
#define DRAWAREA_HH

namespace DrawArea {
    //Experiment data
    double distList[14] = {10., 20., 30., 40., 50., 60., 70., 80.,  90., 100., 110., 120., 130., 140.};
    double npe1200[14] = {6.13, 5.4, 4.85, 4.97, 4.56, 4.47, 3.7, 3.61, 4.44, 4.36, 4.21, 4.27, 4.16, 4.25};
    double npe1250[14] = {6.41, 5.67, 4.79, 4.89, 4.72, 4.41, 4.56, 4.34, 4.24, 4.27, 4.11, 4.26, 4.08, 4.42};
    double npe1300[14] = {7.29, 5.9, 5.3, 4.84, 4.73, 4.47, 4.18, 4.1, 4.21, 3.91, 4.04, 4.12, 3.71, 3.84};
    double npe1350[14] = {7.89, 6.35, 5.64, 5.27, 5.18, 4.86, 4.45, 4.4, 4.26, 4.23, 4.19, 4.11, 4.01, 4.43};
    double npe1400[14] = {8.82, 7.46, 6.86, 6.52, 6.12, 5.68, 5.28, 5.41, 5.28, 5.22, 5.1, 5.07, 4.99, 4.78};

    //Define the area filling function
    inline std::vector<TGraph*> FillBetweenSegmented(TGraph *gr1, TGraph *gr2, Color_t FillColor, Style_t FillStyle, Color_t LineColor) {
        std::vector<TGraph*> areas;

        const int nPoints = 14;

        //Extract four adjacent points from 2 graphs and fill the area of the trapezoid that these points form
        for (int i = 0; i < nPoints - 1; i++) {
            double x1Left, y1Left;
            double x1Right, y1Right;
            double x2Left, y2Left;
            double x2Right, y2Right;

            gr1 -> GetPoint(i, x1Left, y1Left);
            gr1 -> GetPoint(i + 1, x1Right, y1Right);
            gr2 -> GetPoint(i, x2Left, y2Left);
            gr2 -> GetPoint(i + 1, x2Right, y2Right);

            auto* area = new TGraph(4);

            area -> SetPoint(0, x1Left, y1Left);
            area -> SetPoint(1, x1Right, y1Right);
            area -> SetPoint(2, x2Right, y2Right);
            area -> SetPoint(3, x2Left, y2Left);

            area -> SetFillColor(FillColor);
            area -> SetFillStyle(FillStyle);
            area -> SetLineColor(LineColor);

            areas.push_back(area);
        }
        return areas;
    }

    //Fill area for each experiment result graphs at 5 different HVs
    inline TGraph* DrawPlot() {
        TGraph *graph1200 = new TGraph(14, distList, npe1200);
        TGraph *graph1250 = new TGraph(14, distList, npe1250);
        TGraph *graph1300 = new TGraph(14, distList, npe1300);
        TGraph *graph1350 = new TGraph(14, distList, npe1350);
        TGraph *graph1400 = new TGraph(14, distList, npe1400);

        std::vector<TGraph*> graphs = {graph1200, graph1250, graph1300, graph1350, graph1400};
        std::vector<TGraph*> fillArea;

        for (size_t i = 0; i < graphs.size() - 1; i++) {
            auto areas = FillBetweenSegmented(graphs[i], graphs[i + 1], 96, 3002, kRed);

            for (auto* area : areas) {
                area -> Draw("F SAME");
                fillArea.push_back(area);
            }
        }
        return fillArea[0];
    }

    inline TGraph* DrawPlotForFastSim() {
        double npe1200Norm[14] = {0.0};
        double npe1250Norm[14] = {0.0};
        double npe1300Norm[14] = {0.0};
        double npe1350Norm[14] = {0.0};
        double npe1400Norm[14] = {0.0};
        double scale = 0.46675;

        for (int i = 0; i < 14; i++) {
            npe1200Norm[i] = npe1200[i] / npe1200[0] * scale;
            npe1250Norm[i] = npe1250[i] / npe1250[0] * scale;
            npe1300Norm[i] = npe1300[i] / npe1300[0] * scale;
            npe1350Norm[i] = npe1350[i] / npe1350[0] * scale;
            npe1400Norm[i] = npe1400[i] / npe1400[0] * scale;
        }

        TGraph *graph1200Norm = new TGraph(14, distList, npe1200Norm);
        TGraph *graph1250Norm = new TGraph(14, distList, npe1250Norm);
        TGraph *graph1300Norm = new TGraph(14, distList, npe1300Norm);
        TGraph *graph1350Norm = new TGraph(14, distList, npe1350Norm);
        TGraph *graph1400Norm = new TGraph(14, distList, npe1400Norm);

        std::vector<TGraph*> graphs = {graph1200Norm, graph1250Norm, graph1300Norm, graph1350Norm, graph1400Norm};
        std::vector<TGraph*> fillAreaNorm;

        for (size_t i = 0; i < graphs.size() - 1; i++) {
            auto areas = FillBetweenSegmented(graphs[i], graphs[i + 1], 96, 3002, kRed);

            for (auto* area : areas) {
                area -> Draw("F SAME");
                fillAreaNorm.push_back(area);
            }
        }
        return fillAreaNorm[0];
    }
}
#endif