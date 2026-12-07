#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_6821690999117414854) {
   out_6821690999117414854[0] = delta_x[0] + nom_x[0];
   out_6821690999117414854[1] = delta_x[1] + nom_x[1];
   out_6821690999117414854[2] = delta_x[2] + nom_x[2];
   out_6821690999117414854[3] = delta_x[3] + nom_x[3];
   out_6821690999117414854[4] = delta_x[4] + nom_x[4];
   out_6821690999117414854[5] = delta_x[5] + nom_x[5];
   out_6821690999117414854[6] = delta_x[6] + nom_x[6];
   out_6821690999117414854[7] = delta_x[7] + nom_x[7];
   out_6821690999117414854[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5380612054158578746) {
   out_5380612054158578746[0] = -nom_x[0] + true_x[0];
   out_5380612054158578746[1] = -nom_x[1] + true_x[1];
   out_5380612054158578746[2] = -nom_x[2] + true_x[2];
   out_5380612054158578746[3] = -nom_x[3] + true_x[3];
   out_5380612054158578746[4] = -nom_x[4] + true_x[4];
   out_5380612054158578746[5] = -nom_x[5] + true_x[5];
   out_5380612054158578746[6] = -nom_x[6] + true_x[6];
   out_5380612054158578746[7] = -nom_x[7] + true_x[7];
   out_5380612054158578746[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_2285836057342473338) {
   out_2285836057342473338[0] = 1.0;
   out_2285836057342473338[1] = 0.0;
   out_2285836057342473338[2] = 0.0;
   out_2285836057342473338[3] = 0.0;
   out_2285836057342473338[4] = 0.0;
   out_2285836057342473338[5] = 0.0;
   out_2285836057342473338[6] = 0.0;
   out_2285836057342473338[7] = 0.0;
   out_2285836057342473338[8] = 0.0;
   out_2285836057342473338[9] = 0.0;
   out_2285836057342473338[10] = 1.0;
   out_2285836057342473338[11] = 0.0;
   out_2285836057342473338[12] = 0.0;
   out_2285836057342473338[13] = 0.0;
   out_2285836057342473338[14] = 0.0;
   out_2285836057342473338[15] = 0.0;
   out_2285836057342473338[16] = 0.0;
   out_2285836057342473338[17] = 0.0;
   out_2285836057342473338[18] = 0.0;
   out_2285836057342473338[19] = 0.0;
   out_2285836057342473338[20] = 1.0;
   out_2285836057342473338[21] = 0.0;
   out_2285836057342473338[22] = 0.0;
   out_2285836057342473338[23] = 0.0;
   out_2285836057342473338[24] = 0.0;
   out_2285836057342473338[25] = 0.0;
   out_2285836057342473338[26] = 0.0;
   out_2285836057342473338[27] = 0.0;
   out_2285836057342473338[28] = 0.0;
   out_2285836057342473338[29] = 0.0;
   out_2285836057342473338[30] = 1.0;
   out_2285836057342473338[31] = 0.0;
   out_2285836057342473338[32] = 0.0;
   out_2285836057342473338[33] = 0.0;
   out_2285836057342473338[34] = 0.0;
   out_2285836057342473338[35] = 0.0;
   out_2285836057342473338[36] = 0.0;
   out_2285836057342473338[37] = 0.0;
   out_2285836057342473338[38] = 0.0;
   out_2285836057342473338[39] = 0.0;
   out_2285836057342473338[40] = 1.0;
   out_2285836057342473338[41] = 0.0;
   out_2285836057342473338[42] = 0.0;
   out_2285836057342473338[43] = 0.0;
   out_2285836057342473338[44] = 0.0;
   out_2285836057342473338[45] = 0.0;
   out_2285836057342473338[46] = 0.0;
   out_2285836057342473338[47] = 0.0;
   out_2285836057342473338[48] = 0.0;
   out_2285836057342473338[49] = 0.0;
   out_2285836057342473338[50] = 1.0;
   out_2285836057342473338[51] = 0.0;
   out_2285836057342473338[52] = 0.0;
   out_2285836057342473338[53] = 0.0;
   out_2285836057342473338[54] = 0.0;
   out_2285836057342473338[55] = 0.0;
   out_2285836057342473338[56] = 0.0;
   out_2285836057342473338[57] = 0.0;
   out_2285836057342473338[58] = 0.0;
   out_2285836057342473338[59] = 0.0;
   out_2285836057342473338[60] = 1.0;
   out_2285836057342473338[61] = 0.0;
   out_2285836057342473338[62] = 0.0;
   out_2285836057342473338[63] = 0.0;
   out_2285836057342473338[64] = 0.0;
   out_2285836057342473338[65] = 0.0;
   out_2285836057342473338[66] = 0.0;
   out_2285836057342473338[67] = 0.0;
   out_2285836057342473338[68] = 0.0;
   out_2285836057342473338[69] = 0.0;
   out_2285836057342473338[70] = 1.0;
   out_2285836057342473338[71] = 0.0;
   out_2285836057342473338[72] = 0.0;
   out_2285836057342473338[73] = 0.0;
   out_2285836057342473338[74] = 0.0;
   out_2285836057342473338[75] = 0.0;
   out_2285836057342473338[76] = 0.0;
   out_2285836057342473338[77] = 0.0;
   out_2285836057342473338[78] = 0.0;
   out_2285836057342473338[79] = 0.0;
   out_2285836057342473338[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_7644788488624866301) {
   out_7644788488624866301[0] = state[0];
   out_7644788488624866301[1] = state[1];
   out_7644788488624866301[2] = state[2];
   out_7644788488624866301[3] = state[3];
   out_7644788488624866301[4] = state[4];
   out_7644788488624866301[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_7644788488624866301[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_7644788488624866301[7] = state[7];
   out_7644788488624866301[8] = state[8];
}
void F_fun(double *state, double dt, double *out_4038210204519609167) {
   out_4038210204519609167[0] = 1;
   out_4038210204519609167[1] = 0;
   out_4038210204519609167[2] = 0;
   out_4038210204519609167[3] = 0;
   out_4038210204519609167[4] = 0;
   out_4038210204519609167[5] = 0;
   out_4038210204519609167[6] = 0;
   out_4038210204519609167[7] = 0;
   out_4038210204519609167[8] = 0;
   out_4038210204519609167[9] = 0;
   out_4038210204519609167[10] = 1;
   out_4038210204519609167[11] = 0;
   out_4038210204519609167[12] = 0;
   out_4038210204519609167[13] = 0;
   out_4038210204519609167[14] = 0;
   out_4038210204519609167[15] = 0;
   out_4038210204519609167[16] = 0;
   out_4038210204519609167[17] = 0;
   out_4038210204519609167[18] = 0;
   out_4038210204519609167[19] = 0;
   out_4038210204519609167[20] = 1;
   out_4038210204519609167[21] = 0;
   out_4038210204519609167[22] = 0;
   out_4038210204519609167[23] = 0;
   out_4038210204519609167[24] = 0;
   out_4038210204519609167[25] = 0;
   out_4038210204519609167[26] = 0;
   out_4038210204519609167[27] = 0;
   out_4038210204519609167[28] = 0;
   out_4038210204519609167[29] = 0;
   out_4038210204519609167[30] = 1;
   out_4038210204519609167[31] = 0;
   out_4038210204519609167[32] = 0;
   out_4038210204519609167[33] = 0;
   out_4038210204519609167[34] = 0;
   out_4038210204519609167[35] = 0;
   out_4038210204519609167[36] = 0;
   out_4038210204519609167[37] = 0;
   out_4038210204519609167[38] = 0;
   out_4038210204519609167[39] = 0;
   out_4038210204519609167[40] = 1;
   out_4038210204519609167[41] = 0;
   out_4038210204519609167[42] = 0;
   out_4038210204519609167[43] = 0;
   out_4038210204519609167[44] = 0;
   out_4038210204519609167[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_4038210204519609167[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_4038210204519609167[47] = -dt*stiffness_front*state[0]/state[1];
   out_4038210204519609167[48] = -dt*stiffness_front*state[0]/state[1];
   out_4038210204519609167[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_4038210204519609167[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_4038210204519609167[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_4038210204519609167[52] = dt*stiffness_front*state[0]/state[1];
   out_4038210204519609167[53] = -9.8100000000000005*dt;
   out_4038210204519609167[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_4038210204519609167[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_4038210204519609167[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4038210204519609167[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4038210204519609167[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_4038210204519609167[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_4038210204519609167[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_4038210204519609167[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4038210204519609167[62] = 0;
   out_4038210204519609167[63] = 0;
   out_4038210204519609167[64] = 0;
   out_4038210204519609167[65] = 0;
   out_4038210204519609167[66] = 0;
   out_4038210204519609167[67] = 0;
   out_4038210204519609167[68] = 0;
   out_4038210204519609167[69] = 0;
   out_4038210204519609167[70] = 1;
   out_4038210204519609167[71] = 0;
   out_4038210204519609167[72] = 0;
   out_4038210204519609167[73] = 0;
   out_4038210204519609167[74] = 0;
   out_4038210204519609167[75] = 0;
   out_4038210204519609167[76] = 0;
   out_4038210204519609167[77] = 0;
   out_4038210204519609167[78] = 0;
   out_4038210204519609167[79] = 0;
   out_4038210204519609167[80] = 1;
}
void h_25(double *state, double *unused, double *out_6508499602862313303) {
   out_6508499602862313303[0] = state[6];
}
void H_25(double *state, double *unused, double *out_6907352168569763899) {
   out_6907352168569763899[0] = 0;
   out_6907352168569763899[1] = 0;
   out_6907352168569763899[2] = 0;
   out_6907352168569763899[3] = 0;
   out_6907352168569763899[4] = 0;
   out_6907352168569763899[5] = 0;
   out_6907352168569763899[6] = 1;
   out_6907352168569763899[7] = 0;
   out_6907352168569763899[8] = 0;
}
void h_24(double *state, double *unused, double *out_4749386460477930707) {
   out_4749386460477930707[0] = state[4];
   out_4749386460477930707[1] = state[5];
}
void H_24(double *state, double *unused, double *out_9080001767575263465) {
   out_9080001767575263465[0] = 0;
   out_9080001767575263465[1] = 0;
   out_9080001767575263465[2] = 0;
   out_9080001767575263465[3] = 0;
   out_9080001767575263465[4] = 1;
   out_9080001767575263465[5] = 0;
   out_9080001767575263465[6] = 0;
   out_9080001767575263465[7] = 0;
   out_9080001767575263465[8] = 0;
   out_9080001767575263465[9] = 0;
   out_9080001767575263465[10] = 0;
   out_9080001767575263465[11] = 0;
   out_9080001767575263465[12] = 0;
   out_9080001767575263465[13] = 0;
   out_9080001767575263465[14] = 1;
   out_9080001767575263465[15] = 0;
   out_9080001767575263465[16] = 0;
   out_9080001767575263465[17] = 0;
}
void h_30(double *state, double *unused, double *out_5057868210233430136) {
   out_5057868210233430136[0] = state[4];
}
void H_30(double *state, double *unused, double *out_7011695575012179519) {
   out_7011695575012179519[0] = 0;
   out_7011695575012179519[1] = 0;
   out_7011695575012179519[2] = 0;
   out_7011695575012179519[3] = 0;
   out_7011695575012179519[4] = 1;
   out_7011695575012179519[5] = 0;
   out_7011695575012179519[6] = 0;
   out_7011695575012179519[7] = 0;
   out_7011695575012179519[8] = 0;
}
void h_26(double *state, double *unused, double *out_168039005601894811) {
   out_168039005601894811[0] = state[7];
}
void H_26(double *state, double *unused, double *out_7797888586265731493) {
   out_7797888586265731493[0] = 0;
   out_7797888586265731493[1] = 0;
   out_7797888586265731493[2] = 0;
   out_7797888586265731493[3] = 0;
   out_7797888586265731493[4] = 0;
   out_7797888586265731493[5] = 0;
   out_7797888586265731493[6] = 0;
   out_7797888586265731493[7] = 1;
   out_7797888586265731493[8] = 0;
}
void h_27(double *state, double *unused, double *out_8532722420035930806) {
   out_8532722420035930806[0] = state[3];
}
void H_27(double *state, double *unused, double *out_4836932263211754608) {
   out_4836932263211754608[0] = 0;
   out_4836932263211754608[1] = 0;
   out_4836932263211754608[2] = 0;
   out_4836932263211754608[3] = 1;
   out_4836932263211754608[4] = 0;
   out_4836932263211754608[5] = 0;
   out_4836932263211754608[6] = 0;
   out_4836932263211754608[7] = 0;
   out_4836932263211754608[8] = 0;
}
void h_29(double *state, double *unused, double *out_8387202595815275835) {
   out_8387202595815275835[0] = state[1];
}
void H_29(double *state, double *unused, double *out_7521926919326571703) {
   out_7521926919326571703[0] = 0;
   out_7521926919326571703[1] = 1;
   out_7521926919326571703[2] = 0;
   out_7521926919326571703[3] = 0;
   out_7521926919326571703[4] = 0;
   out_7521926919326571703[5] = 0;
   out_7521926919326571703[6] = 0;
   out_7521926919326571703[7] = 0;
   out_7521926919326571703[8] = 0;
}
void h_28(double *state, double *unused, double *out_8970511800771958375) {
   out_8970511800771958375[0] = state[0];
}
void H_28(double *state, double *unused, double *out_8961186882817653662) {
   out_8961186882817653662[0] = 1;
   out_8961186882817653662[1] = 0;
   out_8961186882817653662[2] = 0;
   out_8961186882817653662[3] = 0;
   out_8961186882817653662[4] = 0;
   out_8961186882817653662[5] = 0;
   out_8961186882817653662[6] = 0;
   out_8961186882817653662[7] = 0;
   out_8961186882817653662[8] = 0;
}
void h_31(double *state, double *unused, double *out_5771130430876104010) {
   out_5771130430876104010[0] = state[8];
}
void H_31(double *state, double *unused, double *out_7171680484032380017) {
   out_7171680484032380017[0] = 0;
   out_7171680484032380017[1] = 0;
   out_7171680484032380017[2] = 0;
   out_7171680484032380017[3] = 0;
   out_7171680484032380017[4] = 0;
   out_7171680484032380017[5] = 0;
   out_7171680484032380017[6] = 0;
   out_7171680484032380017[7] = 0;
   out_7171680484032380017[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_6821690999117414854) {
  err_fun(nom_x, delta_x, out_6821690999117414854);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5380612054158578746) {
  inv_err_fun(nom_x, true_x, out_5380612054158578746);
}
void car_H_mod_fun(double *state, double *out_2285836057342473338) {
  H_mod_fun(state, out_2285836057342473338);
}
void car_f_fun(double *state, double dt, double *out_7644788488624866301) {
  f_fun(state,  dt, out_7644788488624866301);
}
void car_F_fun(double *state, double dt, double *out_4038210204519609167) {
  F_fun(state,  dt, out_4038210204519609167);
}
void car_h_25(double *state, double *unused, double *out_6508499602862313303) {
  h_25(state, unused, out_6508499602862313303);
}
void car_H_25(double *state, double *unused, double *out_6907352168569763899) {
  H_25(state, unused, out_6907352168569763899);
}
void car_h_24(double *state, double *unused, double *out_4749386460477930707) {
  h_24(state, unused, out_4749386460477930707);
}
void car_H_24(double *state, double *unused, double *out_9080001767575263465) {
  H_24(state, unused, out_9080001767575263465);
}
void car_h_30(double *state, double *unused, double *out_5057868210233430136) {
  h_30(state, unused, out_5057868210233430136);
}
void car_H_30(double *state, double *unused, double *out_7011695575012179519) {
  H_30(state, unused, out_7011695575012179519);
}
void car_h_26(double *state, double *unused, double *out_168039005601894811) {
  h_26(state, unused, out_168039005601894811);
}
void car_H_26(double *state, double *unused, double *out_7797888586265731493) {
  H_26(state, unused, out_7797888586265731493);
}
void car_h_27(double *state, double *unused, double *out_8532722420035930806) {
  h_27(state, unused, out_8532722420035930806);
}
void car_H_27(double *state, double *unused, double *out_4836932263211754608) {
  H_27(state, unused, out_4836932263211754608);
}
void car_h_29(double *state, double *unused, double *out_8387202595815275835) {
  h_29(state, unused, out_8387202595815275835);
}
void car_H_29(double *state, double *unused, double *out_7521926919326571703) {
  H_29(state, unused, out_7521926919326571703);
}
void car_h_28(double *state, double *unused, double *out_8970511800771958375) {
  h_28(state, unused, out_8970511800771958375);
}
void car_H_28(double *state, double *unused, double *out_8961186882817653662) {
  H_28(state, unused, out_8961186882817653662);
}
void car_h_31(double *state, double *unused, double *out_5771130430876104010) {
  h_31(state, unused, out_5771130430876104010);
}
void car_H_31(double *state, double *unused, double *out_7171680484032380017) {
  H_31(state, unused, out_7171680484032380017);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
