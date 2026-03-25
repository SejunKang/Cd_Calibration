//This code is used for NPE (# of photoelectrons) calculation of the Geant4 calib simulation.
//NPE calculation is only held for opticalphotons created in valid events, 
//where sufficient amount of energy deposit occured inside the scintillator.
//
//The calculation is based on PMT Quantum efficiency and Angular response.
//Quantum efficiency data source: Hamamatsu R7725 Datasheet
//Angular response data source: Hamamatsu PMT Handbook 4ed

//Headers
#include "../include/dist.hh"

void photoncounting()
{
//---------------------------------------------------------------------------------
//Plot QE and Angular response graphs using the following discrete data points 
//---------------------------------------------------------------------------------
//Quantum efficiency data points
double photonEgy[72] = {5.0, 5.0, 4.76, 4.71, 4.66, 4.6, 4.55, 4.51, 4.46, 4.41, 4.37, 4.3, 4.23, 4.17, 
                        4.05, 3.92, 3.76, 3.62, 3.47, 3.34, 3.24, 3.13, 3.03, 2.92, 2.83, 2.74, 2.67, 2.6, 
                        2.53, 2.47, 2.41, 2.37, 2.34, 2.31, 2.29, 2.27, 2.23, 2.21, 2.18, 2.14, 2.11, 2.08, 
                        2.06, 2.04, 2.02, 2.01, 1.99, 1.98, 1.97, 1.96, 1.95, 1.94, 1.93, 1.92, 1.9, 1.9, 1.88, 
                        1.87, 1.87, 1.86, 1.85, 1.84, 1.83, 1.83, 1.82, 1.81, 1.8, 1.79, 1.79, 1.78, 1.77, 1.77};

double QE[72] = {0.0, 0.0, 2.08, 2.48, 2.95, 3.51, 4.25, 5.15, 6.35, 7.7, 9.33, 11.1, 13.22, 15.47, 18.1, 
                20.45, 22.7, 24.34, 25.65, 26.1, 26.1, 25.65, 25.21, 24.34, 23.51, 21.92, 19.74, 18.1, 16.58, 
                15.47, 13.69, 12.33, 10.72, 9.33, 8.25, 6.93, 6.03, 5.34, 4.56, 3.97, 3.39, 2.9, 2.52, 2.19, 1.84, 
                1.57, 1.35, 1.15, 0.98, 0.87, 0.77, 0.67, 0.59, 0.51, 0.43, 0.36, 0.31, 0.26, 0.22, 0.18, 0.15, 0.13, 
                0.11, 0.09, 0.07, 0.06, 0.05, 0.04, 0.04, 0.03, 0.0, 0.0};

//Angular response data points
double cosTheta[19] = {1.0, 0.996, 0.983, 0.966, 0.939, 0.908, 0.867, 0.82, 0.766, 0.711, 
                        0.646, 0.572, 0.502, 0.434, 0.358, 0.269, 0.183, 0.101, 0.013};

double response[19] = {0.832, 0.8197, 0.8176, 0.8197, 0.8176, 0.8176, 0.8094, 0.7992, 0.7848, 
                        0.7418, 0.709, 0.6578, 0.6168, 0.5225, 0.4365, 0.334, 0.2049, 0.0881, 0.0246};

//Plot the data points as dot graphs
TGraph *gr_qe = new TGraph(72, photonEgy, QE);
TGraph *gr_angle = new TGraph(19, cosTheta, response);

gr_qe -> SetTitle("Quantum Efficiency Plot;Energy [eV];Quantum Efficiency [%]");
gr_qe -> SetMarkerStyle(8);
gr_qe -> SetMarkerSize(1);
gr_qe -> SetMarkerColor(kBlack);

gr_angle -> SetTitle("Angular Response Plot;cos #theta;Angular Response [a.u.]");
gr_angle -> SetMarkerStyle(8);
gr_angle -> SetMarkerSize(1);
gr_angle -> SetMarkerColor(kBlack);

//---------------------------------------------------------------------------------
//Splining the discrete data points to make a smooth curve
//Quintic spline is used, where graph smoothing has been done in advance.
//This is crucial to prevent underfitting error.
//---------------------------------------------------------------------------------
//Graph smoothing
auto smooth = new TGraphSmooth("normal");
TGraph *sm_qe = smooth -> SmoothKern(gr_qe, "normal");
TGraph *sm_angle = smooth -> SmoothKern(gr_angle, "normal");

//Quintic spline for each graphs
auto splineQE = new TSpline5("splineQE", gr_qe);
splineQE -> SetLineColor(kRed);
splineQE -> SetLineWidth(2);

auto splineAng = new TSpline5("splineAng", gr_angle);
splineAng -> SetLineColor(kRed);
splineAng -> SetLineWidth(2);

//Draw QE graph & spline curve
TCanvas *c1 = new TCanvas();
c1 -> Divide(2,1);
c1 -> cd(1);
gPad -> SetGrid();
gr_qe -> Draw("AP");
splineQE -> Draw("same");

auto legendQE = new TLegend(0.7,0.8,0.9,0.9);
legendQE -> AddEntry(gr_qe, "Data Points", "p");
legendQE -> AddEntry(splineQE, "Spline Curve", "lp");
legendQE -> Draw();

//Draw angular response graph & spline curve
c1 -> cd(2);
gPad -> SetGrid();
gr_angle -> Draw("AP");
splineAng -> Draw("same");

auto legendAngle = new TLegend(0.1,0.8,0.3,0.9);
legendAngle -> AddEntry(gr_angle, "Data Points", "p");
legendAngle -> AddEntry(splineAng, "Spline Curve", "lp");
legendAngle -> Draw();   

//---------------------------------------------------------------------------------
//Calculating the number of valid events, which created more photons than the "cut" value in EventAction.cc
//For the invalid events, which generated insufficient amount of photons, their eventIDs are recorded in "numbers_nt_Eid.csv", 
//and the number of them subtracted from 1000 (= esize) becomes the accurate number of the valid events
//---------------------------------------------------------------------------------
//Open the csv file and read the eIDs recorded in it
fstream eIDfile;
eIDfile.open("numbers_nt_Eid.csv", ios::in);
std::vector<int> eIDVec;
std::string eIDlist;

//Save the eIDs in the file as elements in an integer vector
while (std::getline(eIDfile, eIDlist))
{
    std::stringstream sts(eIDlist);
    int value;
    if (sts >> value) eIDVec.push_back(value);
}
eIDfile.close();

//Number of critical events
int esize = 1000 - eIDVec.size();

//---------------------------------------------------------------------------------
//Reading Geant4 simulation results from "numbers_nt_num.csv"
//The recorded data have the form of three tuples separated by ","
//which are <Photon Energy [eV], EventID, cos(incident angle)>
//---------------------------------------------------------------------------------
//Vector that save the whole data as tuple (used for filtering valid events)
std::vector<std::tuple<double, int, double>> RawDataVec;

//Open the csv file and read the raw data recorded in it
fstream Datafile;
Datafile.open("numbers_nt_num.csv", ios::in);
std::string Datalist;

//Convert the raw data string as tuple-vector form
while (std::getline(Datafile, Datalist))
{
    std::stringstream stsTuple(Datalist);
    std::string ERaw, eIDRaw, cosRaw;

    //Distinguish the type of the recorded data separated by "," and save them in each tuple
    if (std::getline(stsTuple, ERaw, ',') && std::getline(stsTuple, eIDRaw, ',') && std::getline(stsTuple, cosRaw, ','))
    {
        double EDataValue = std::stod(ERaw);
        int eIDDataValue = std::stoi(eIDRaw);
        double cosDataValue = std::stod(cosRaw);
        std::tuple<double,int,double> tuple = std::make_tuple(EDataValue, eIDDataValue, cosDataValue);
        RawDataVec.push_back(tuple);
    }
}
Datafile.close();

//---------------------------------------------------------------------------------
//Find the energies and angles generated from valid events, and save them each in individual vectors
//---------------------------------------------------------------------------------
//Define individual vectors for energy and angle
std::vector<double> Energy, Angle;

for (const auto& DataTuple : RawDataVec)
{
    double Energy_comp = std::get<0>(DataTuple);
    double Angle_comp = std::get<2>(DataTuple);

    //If the second component of the tuple (eID) is listed in eIDVec, the corresponding tuple is considered invalid
    //Save data only from the vaild events to the individual vectors
    if (std::find(eIDVec.begin(), eIDVec.end(), std::get<1>(DataTuple)) == eIDVec.end())    //eIDVec.end() is a null element
    {
        //The refined simulation data sets
        Energy.push_back(Energy_comp);
        Angle.push_back(Angle_comp);
    }
}

//---------------------------------------------------------------------------------
//Applying Angular response to the refined simulation data set
//---------------------------------------------------------------------------------
std::vector<double> AR_ValueSet;

for (double Angle_line : Angle)
{
    double AR_Value = splineAng -> Eval(Angle_line);

    //Accept the cosine values only between 0.013 and 1.0
    //and set the value as zero elsewhere
    if (Angle_line >= 0.013 && Angle_line <= 1.0) AR_ValueSet.push_back(AR_Value);
    else AR_ValueSet.push_back(0.0);
}

//---------------------------------------------------------------------------------
//Applying Quantum efficiency to the refined simulation data set
//---------------------------------------------------------------------------------
std::vector<double> QE_ValueSet;

for (double Energy_line : Energy)
{
    double QE_Value = splineQE -> Eval(Energy_line);

    //Accept the energy values only between 0.0 and 26.1
    //and set the value as zero elsewhere
    if (0.0 <= Energy_line && Energy_line <= 26.1) QE_ValueSet.push_back(QE_Value);
    else QE_ValueSet.push_back(0.0);
}

//---------------------------------------------------------------------------------
//Calculating the final NPE value using the previously acquired data vectors
//The dot product of the AR_ValueSet and QE_ValueSet vectors are considered as total NPEs generated in the simulation
//Then by dividing the product by the number of valid events (esize), one can get the mean NPE in the simulation
//---------------------------------------------------------------------------------
double totalNPE = std::inner_product(AR_ValueSet.begin(), AR_ValueSet.end(), QE_ValueSet.begin(), 0.0);  //The number of total NPEs generated in the simulation
double NPE = totalNPE/esize;    //Mean NPE value
double ratio = totalNPE/AR_ValueSet.size();    //The ratio of the mean NPE with the number of photons that entered the PMT
//Since the unit of QE is already %, the unit of "ratio" automatically becomes %.

//---------------------------------------------------------------------------------
//Print out the calculatd values in the terminal
//---------------------------------------------------------------------------------
std::string title = "---------------<Analysis Table at Distance " + std::to_string(dist) + " cm>---------------";
std::cout << "\n" << title << std::endl;
std::cout << "1. Mean NPE (Based on QE & AR) = " << std::fixed << std::setprecision(2) << NPE << std::endl;
std::cout << "2. Mean number of photons that entered the PMT = " << AR_ValueSet.size()/esize << std::endl;
std::cout << "3. Ratio between 1 & 2 = " << ratio << "%" << std::endl;
std::cout << "4. Number of valid entries = " << esize << std::endl;
std::cout << "5. Number of photons generated in valid entries = " << AR_ValueSet.size() << std::endl;
std::cout << "6. Number of photons generated in all entries = " << RawDataVec.size() << std::endl;
std::cout << std::string(title.length(), '-') << "\n" << std::endl;
}