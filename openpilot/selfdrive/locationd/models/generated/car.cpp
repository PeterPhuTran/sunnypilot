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
void err_fun(double *nom_x, double *delta_x, double *out_5218463260829883133) {
   out_5218463260829883133[0] = delta_x[0] + nom_x[0];
   out_5218463260829883133[1] = delta_x[1] + nom_x[1];
   out_5218463260829883133[2] = delta_x[2] + nom_x[2];
   out_5218463260829883133[3] = delta_x[3] + nom_x[3];
   out_5218463260829883133[4] = delta_x[4] + nom_x[4];
   out_5218463260829883133[5] = delta_x[5] + nom_x[5];
   out_5218463260829883133[6] = delta_x[6] + nom_x[6];
   out_5218463260829883133[7] = delta_x[7] + nom_x[7];
   out_5218463260829883133[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2294236317829727262) {
   out_2294236317829727262[0] = -nom_x[0] + true_x[0];
   out_2294236317829727262[1] = -nom_x[1] + true_x[1];
   out_2294236317829727262[2] = -nom_x[2] + true_x[2];
   out_2294236317829727262[3] = -nom_x[3] + true_x[3];
   out_2294236317829727262[4] = -nom_x[4] + true_x[4];
   out_2294236317829727262[5] = -nom_x[5] + true_x[5];
   out_2294236317829727262[6] = -nom_x[6] + true_x[6];
   out_2294236317829727262[7] = -nom_x[7] + true_x[7];
   out_2294236317829727262[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_2984512307514620901) {
   out_2984512307514620901[0] = 1.0;
   out_2984512307514620901[1] = 0.0;
   out_2984512307514620901[2] = 0.0;
   out_2984512307514620901[3] = 0.0;
   out_2984512307514620901[4] = 0.0;
   out_2984512307514620901[5] = 0.0;
   out_2984512307514620901[6] = 0.0;
   out_2984512307514620901[7] = 0.0;
   out_2984512307514620901[8] = 0.0;
   out_2984512307514620901[9] = 0.0;
   out_2984512307514620901[10] = 1.0;
   out_2984512307514620901[11] = 0.0;
   out_2984512307514620901[12] = 0.0;
   out_2984512307514620901[13] = 0.0;
   out_2984512307514620901[14] = 0.0;
   out_2984512307514620901[15] = 0.0;
   out_2984512307514620901[16] = 0.0;
   out_2984512307514620901[17] = 0.0;
   out_2984512307514620901[18] = 0.0;
   out_2984512307514620901[19] = 0.0;
   out_2984512307514620901[20] = 1.0;
   out_2984512307514620901[21] = 0.0;
   out_2984512307514620901[22] = 0.0;
   out_2984512307514620901[23] = 0.0;
   out_2984512307514620901[24] = 0.0;
   out_2984512307514620901[25] = 0.0;
   out_2984512307514620901[26] = 0.0;
   out_2984512307514620901[27] = 0.0;
   out_2984512307514620901[28] = 0.0;
   out_2984512307514620901[29] = 0.0;
   out_2984512307514620901[30] = 1.0;
   out_2984512307514620901[31] = 0.0;
   out_2984512307514620901[32] = 0.0;
   out_2984512307514620901[33] = 0.0;
   out_2984512307514620901[34] = 0.0;
   out_2984512307514620901[35] = 0.0;
   out_2984512307514620901[36] = 0.0;
   out_2984512307514620901[37] = 0.0;
   out_2984512307514620901[38] = 0.0;
   out_2984512307514620901[39] = 0.0;
   out_2984512307514620901[40] = 1.0;
   out_2984512307514620901[41] = 0.0;
   out_2984512307514620901[42] = 0.0;
   out_2984512307514620901[43] = 0.0;
   out_2984512307514620901[44] = 0.0;
   out_2984512307514620901[45] = 0.0;
   out_2984512307514620901[46] = 0.0;
   out_2984512307514620901[47] = 0.0;
   out_2984512307514620901[48] = 0.0;
   out_2984512307514620901[49] = 0.0;
   out_2984512307514620901[50] = 1.0;
   out_2984512307514620901[51] = 0.0;
   out_2984512307514620901[52] = 0.0;
   out_2984512307514620901[53] = 0.0;
   out_2984512307514620901[54] = 0.0;
   out_2984512307514620901[55] = 0.0;
   out_2984512307514620901[56] = 0.0;
   out_2984512307514620901[57] = 0.0;
   out_2984512307514620901[58] = 0.0;
   out_2984512307514620901[59] = 0.0;
   out_2984512307514620901[60] = 1.0;
   out_2984512307514620901[61] = 0.0;
   out_2984512307514620901[62] = 0.0;
   out_2984512307514620901[63] = 0.0;
   out_2984512307514620901[64] = 0.0;
   out_2984512307514620901[65] = 0.0;
   out_2984512307514620901[66] = 0.0;
   out_2984512307514620901[67] = 0.0;
   out_2984512307514620901[68] = 0.0;
   out_2984512307514620901[69] = 0.0;
   out_2984512307514620901[70] = 1.0;
   out_2984512307514620901[71] = 0.0;
   out_2984512307514620901[72] = 0.0;
   out_2984512307514620901[73] = 0.0;
   out_2984512307514620901[74] = 0.0;
   out_2984512307514620901[75] = 0.0;
   out_2984512307514620901[76] = 0.0;
   out_2984512307514620901[77] = 0.0;
   out_2984512307514620901[78] = 0.0;
   out_2984512307514620901[79] = 0.0;
   out_2984512307514620901[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_4260717911966131478) {
   out_4260717911966131478[0] = state[0];
   out_4260717911966131478[1] = state[1];
   out_4260717911966131478[2] = state[2];
   out_4260717911966131478[3] = state[3];
   out_4260717911966131478[4] = state[4];
   out_4260717911966131478[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_4260717911966131478[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_4260717911966131478[7] = state[7];
   out_4260717911966131478[8] = state[8];
}
void F_fun(double *state, double dt, double *out_4061780281772992483) {
   out_4061780281772992483[0] = 1;
   out_4061780281772992483[1] = 0;
   out_4061780281772992483[2] = 0;
   out_4061780281772992483[3] = 0;
   out_4061780281772992483[4] = 0;
   out_4061780281772992483[5] = 0;
   out_4061780281772992483[6] = 0;
   out_4061780281772992483[7] = 0;
   out_4061780281772992483[8] = 0;
   out_4061780281772992483[9] = 0;
   out_4061780281772992483[10] = 1;
   out_4061780281772992483[11] = 0;
   out_4061780281772992483[12] = 0;
   out_4061780281772992483[13] = 0;
   out_4061780281772992483[14] = 0;
   out_4061780281772992483[15] = 0;
   out_4061780281772992483[16] = 0;
   out_4061780281772992483[17] = 0;
   out_4061780281772992483[18] = 0;
   out_4061780281772992483[19] = 0;
   out_4061780281772992483[20] = 1;
   out_4061780281772992483[21] = 0;
   out_4061780281772992483[22] = 0;
   out_4061780281772992483[23] = 0;
   out_4061780281772992483[24] = 0;
   out_4061780281772992483[25] = 0;
   out_4061780281772992483[26] = 0;
   out_4061780281772992483[27] = 0;
   out_4061780281772992483[28] = 0;
   out_4061780281772992483[29] = 0;
   out_4061780281772992483[30] = 1;
   out_4061780281772992483[31] = 0;
   out_4061780281772992483[32] = 0;
   out_4061780281772992483[33] = 0;
   out_4061780281772992483[34] = 0;
   out_4061780281772992483[35] = 0;
   out_4061780281772992483[36] = 0;
   out_4061780281772992483[37] = 0;
   out_4061780281772992483[38] = 0;
   out_4061780281772992483[39] = 0;
   out_4061780281772992483[40] = 1;
   out_4061780281772992483[41] = 0;
   out_4061780281772992483[42] = 0;
   out_4061780281772992483[43] = 0;
   out_4061780281772992483[44] = 0;
   out_4061780281772992483[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_4061780281772992483[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_4061780281772992483[47] = -dt*stiffness_front*state[0]/state[1];
   out_4061780281772992483[48] = -dt*stiffness_front*state[0]/state[1];
   out_4061780281772992483[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_4061780281772992483[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_4061780281772992483[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_4061780281772992483[52] = dt*stiffness_front*state[0]/state[1];
   out_4061780281772992483[53] = -9.8100000000000005*dt;
   out_4061780281772992483[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_4061780281772992483[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_4061780281772992483[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4061780281772992483[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4061780281772992483[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_4061780281772992483[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_4061780281772992483[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_4061780281772992483[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4061780281772992483[62] = 0;
   out_4061780281772992483[63] = 0;
   out_4061780281772992483[64] = 0;
   out_4061780281772992483[65] = 0;
   out_4061780281772992483[66] = 0;
   out_4061780281772992483[67] = 0;
   out_4061780281772992483[68] = 0;
   out_4061780281772992483[69] = 0;
   out_4061780281772992483[70] = 1;
   out_4061780281772992483[71] = 0;
   out_4061780281772992483[72] = 0;
   out_4061780281772992483[73] = 0;
   out_4061780281772992483[74] = 0;
   out_4061780281772992483[75] = 0;
   out_4061780281772992483[76] = 0;
   out_4061780281772992483[77] = 0;
   out_4061780281772992483[78] = 0;
   out_4061780281772992483[79] = 0;
   out_4061780281772992483[80] = 1;
}
void h_25(double *state, double *unused, double *out_1331373617413788396) {
   out_1331373617413788396[0] = state[6];
}
void H_25(double *state, double *unused, double *out_7888204132699285741) {
   out_7888204132699285741[0] = 0;
   out_7888204132699285741[1] = 0;
   out_7888204132699285741[2] = 0;
   out_7888204132699285741[3] = 0;
   out_7888204132699285741[4] = 0;
   out_7888204132699285741[5] = 0;
   out_7888204132699285741[6] = 1;
   out_7888204132699285741[7] = 0;
   out_7888204132699285741[8] = 0;
}
void h_24(double *state, double *unused, double *out_3384501163717609821) {
   out_3384501163717609821[0] = state[4];
   out_3384501163717609821[1] = state[5];
}
void H_24(double *state, double *unused, double *out_3982968134418747774) {
   out_3982968134418747774[0] = 0;
   out_3982968134418747774[1] = 0;
   out_3982968134418747774[2] = 0;
   out_3982968134418747774[3] = 0;
   out_3982968134418747774[4] = 1;
   out_3982968134418747774[5] = 0;
   out_3982968134418747774[6] = 0;
   out_3982968134418747774[7] = 0;
   out_3982968134418747774[8] = 0;
   out_3982968134418747774[9] = 0;
   out_3982968134418747774[10] = 0;
   out_3982968134418747774[11] = 0;
   out_3982968134418747774[12] = 0;
   out_3982968134418747774[13] = 0;
   out_3982968134418747774[14] = 1;
   out_3982968134418747774[15] = 0;
   out_3982968134418747774[16] = 0;
   out_3982968134418747774[17] = 0;
}
void h_30(double *state, double *unused, double *out_6129185146835099929) {
   out_6129185146835099929[0] = state[4];
}
void H_30(double *state, double *unused, double *out_3641849599518649120) {
   out_3641849599518649120[0] = 0;
   out_3641849599518649120[1] = 0;
   out_3641849599518649120[2] = 0;
   out_3641849599518649120[3] = 0;
   out_3641849599518649120[4] = 1;
   out_3641849599518649120[5] = 0;
   out_3641849599518649120[6] = 0;
   out_3641849599518649120[7] = 0;
   out_3641849599518649120[8] = 0;
}
void h_26(double *state, double *unused, double *out_7315885659213606042) {
   out_7315885659213606042[0] = state[7];
}
void H_26(double *state, double *unused, double *out_4146700813825229517) {
   out_4146700813825229517[0] = 0;
   out_4146700813825229517[1] = 0;
   out_4146700813825229517[2] = 0;
   out_4146700813825229517[3] = 0;
   out_4146700813825229517[4] = 0;
   out_4146700813825229517[5] = 0;
   out_4146700813825229517[6] = 0;
   out_4146700813825229517[7] = 1;
   out_4146700813825229517[8] = 0;
}
void h_27(double *state, double *unused, double *out_387863764512125961) {
   out_387863764512125961[0] = state[3];
}
void H_27(double *state, double *unused, double *out_5816612911319074031) {
   out_5816612911319074031[0] = 0;
   out_5816612911319074031[1] = 0;
   out_5816612911319074031[2] = 0;
   out_5816612911319074031[3] = 1;
   out_5816612911319074031[4] = 0;
   out_5816612911319074031[5] = 0;
   out_5816612911319074031[6] = 0;
   out_5816612911319074031[7] = 0;
   out_5816612911319074031[8] = 0;
}
void h_29(double *state, double *unused, double *out_663057826796631850) {
   out_663057826796631850[0] = state[1];
}
void H_29(double *state, double *unused, double *out_7529975638188625064) {
   out_7529975638188625064[0] = 0;
   out_7529975638188625064[1] = 1;
   out_7529975638188625064[2] = 0;
   out_7529975638188625064[3] = 0;
   out_7529975638188625064[4] = 0;
   out_7529975638188625064[5] = 0;
   out_7529975638188625064[6] = 0;
   out_7529975638188625064[7] = 0;
   out_7529975638188625064[8] = 0;
}
void h_28(double *state, double *unused, double *out_6011177752901723185) {
   out_6011177752901723185[0] = state[0];
}
void H_28(double *state, double *unused, double *out_5834369418451395978) {
   out_5834369418451395978[0] = 1;
   out_5834369418451395978[1] = 0;
   out_5834369418451395978[2] = 0;
   out_5834369418451395978[3] = 0;
   out_5834369418451395978[4] = 0;
   out_5834369418451395978[5] = 0;
   out_5834369418451395978[6] = 0;
   out_5834369418451395978[7] = 0;
   out_5834369418451395978[8] = 0;
}
void h_31(double *state, double *unused, double *out_8251259031402742034) {
   out_8251259031402742034[0] = state[8];
}
void H_31(double *state, double *unused, double *out_7918850094576246169) {
   out_7918850094576246169[0] = 0;
   out_7918850094576246169[1] = 0;
   out_7918850094576246169[2] = 0;
   out_7918850094576246169[3] = 0;
   out_7918850094576246169[4] = 0;
   out_7918850094576246169[5] = 0;
   out_7918850094576246169[6] = 0;
   out_7918850094576246169[7] = 0;
   out_7918850094576246169[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_5218463260829883133) {
  err_fun(nom_x, delta_x, out_5218463260829883133);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2294236317829727262) {
  inv_err_fun(nom_x, true_x, out_2294236317829727262);
}
void car_H_mod_fun(double *state, double *out_2984512307514620901) {
  H_mod_fun(state, out_2984512307514620901);
}
void car_f_fun(double *state, double dt, double *out_4260717911966131478) {
  f_fun(state,  dt, out_4260717911966131478);
}
void car_F_fun(double *state, double dt, double *out_4061780281772992483) {
  F_fun(state,  dt, out_4061780281772992483);
}
void car_h_25(double *state, double *unused, double *out_1331373617413788396) {
  h_25(state, unused, out_1331373617413788396);
}
void car_H_25(double *state, double *unused, double *out_7888204132699285741) {
  H_25(state, unused, out_7888204132699285741);
}
void car_h_24(double *state, double *unused, double *out_3384501163717609821) {
  h_24(state, unused, out_3384501163717609821);
}
void car_H_24(double *state, double *unused, double *out_3982968134418747774) {
  H_24(state, unused, out_3982968134418747774);
}
void car_h_30(double *state, double *unused, double *out_6129185146835099929) {
  h_30(state, unused, out_6129185146835099929);
}
void car_H_30(double *state, double *unused, double *out_3641849599518649120) {
  H_30(state, unused, out_3641849599518649120);
}
void car_h_26(double *state, double *unused, double *out_7315885659213606042) {
  h_26(state, unused, out_7315885659213606042);
}
void car_H_26(double *state, double *unused, double *out_4146700813825229517) {
  H_26(state, unused, out_4146700813825229517);
}
void car_h_27(double *state, double *unused, double *out_387863764512125961) {
  h_27(state, unused, out_387863764512125961);
}
void car_H_27(double *state, double *unused, double *out_5816612911319074031) {
  H_27(state, unused, out_5816612911319074031);
}
void car_h_29(double *state, double *unused, double *out_663057826796631850) {
  h_29(state, unused, out_663057826796631850);
}
void car_H_29(double *state, double *unused, double *out_7529975638188625064) {
  H_29(state, unused, out_7529975638188625064);
}
void car_h_28(double *state, double *unused, double *out_6011177752901723185) {
  h_28(state, unused, out_6011177752901723185);
}
void car_H_28(double *state, double *unused, double *out_5834369418451395978) {
  H_28(state, unused, out_5834369418451395978);
}
void car_h_31(double *state, double *unused, double *out_8251259031402742034) {
  h_31(state, unused, out_8251259031402742034);
}
void car_H_31(double *state, double *unused, double *out_7918850094576246169) {
  H_31(state, unused, out_7918850094576246169);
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
