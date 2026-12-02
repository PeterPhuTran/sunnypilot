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
void err_fun(double *nom_x, double *delta_x, double *out_5338539537467249660) {
   out_5338539537467249660[0] = delta_x[0] + nom_x[0];
   out_5338539537467249660[1] = delta_x[1] + nom_x[1];
   out_5338539537467249660[2] = delta_x[2] + nom_x[2];
   out_5338539537467249660[3] = delta_x[3] + nom_x[3];
   out_5338539537467249660[4] = delta_x[4] + nom_x[4];
   out_5338539537467249660[5] = delta_x[5] + nom_x[5];
   out_5338539537467249660[6] = delta_x[6] + nom_x[6];
   out_5338539537467249660[7] = delta_x[7] + nom_x[7];
   out_5338539537467249660[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_9051106561155768401) {
   out_9051106561155768401[0] = -nom_x[0] + true_x[0];
   out_9051106561155768401[1] = -nom_x[1] + true_x[1];
   out_9051106561155768401[2] = -nom_x[2] + true_x[2];
   out_9051106561155768401[3] = -nom_x[3] + true_x[3];
   out_9051106561155768401[4] = -nom_x[4] + true_x[4];
   out_9051106561155768401[5] = -nom_x[5] + true_x[5];
   out_9051106561155768401[6] = -nom_x[6] + true_x[6];
   out_9051106561155768401[7] = -nom_x[7] + true_x[7];
   out_9051106561155768401[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_6056943757456444737) {
   out_6056943757456444737[0] = 1.0;
   out_6056943757456444737[1] = 0.0;
   out_6056943757456444737[2] = 0.0;
   out_6056943757456444737[3] = 0.0;
   out_6056943757456444737[4] = 0.0;
   out_6056943757456444737[5] = 0.0;
   out_6056943757456444737[6] = 0.0;
   out_6056943757456444737[7] = 0.0;
   out_6056943757456444737[8] = 0.0;
   out_6056943757456444737[9] = 0.0;
   out_6056943757456444737[10] = 1.0;
   out_6056943757456444737[11] = 0.0;
   out_6056943757456444737[12] = 0.0;
   out_6056943757456444737[13] = 0.0;
   out_6056943757456444737[14] = 0.0;
   out_6056943757456444737[15] = 0.0;
   out_6056943757456444737[16] = 0.0;
   out_6056943757456444737[17] = 0.0;
   out_6056943757456444737[18] = 0.0;
   out_6056943757456444737[19] = 0.0;
   out_6056943757456444737[20] = 1.0;
   out_6056943757456444737[21] = 0.0;
   out_6056943757456444737[22] = 0.0;
   out_6056943757456444737[23] = 0.0;
   out_6056943757456444737[24] = 0.0;
   out_6056943757456444737[25] = 0.0;
   out_6056943757456444737[26] = 0.0;
   out_6056943757456444737[27] = 0.0;
   out_6056943757456444737[28] = 0.0;
   out_6056943757456444737[29] = 0.0;
   out_6056943757456444737[30] = 1.0;
   out_6056943757456444737[31] = 0.0;
   out_6056943757456444737[32] = 0.0;
   out_6056943757456444737[33] = 0.0;
   out_6056943757456444737[34] = 0.0;
   out_6056943757456444737[35] = 0.0;
   out_6056943757456444737[36] = 0.0;
   out_6056943757456444737[37] = 0.0;
   out_6056943757456444737[38] = 0.0;
   out_6056943757456444737[39] = 0.0;
   out_6056943757456444737[40] = 1.0;
   out_6056943757456444737[41] = 0.0;
   out_6056943757456444737[42] = 0.0;
   out_6056943757456444737[43] = 0.0;
   out_6056943757456444737[44] = 0.0;
   out_6056943757456444737[45] = 0.0;
   out_6056943757456444737[46] = 0.0;
   out_6056943757456444737[47] = 0.0;
   out_6056943757456444737[48] = 0.0;
   out_6056943757456444737[49] = 0.0;
   out_6056943757456444737[50] = 1.0;
   out_6056943757456444737[51] = 0.0;
   out_6056943757456444737[52] = 0.0;
   out_6056943757456444737[53] = 0.0;
   out_6056943757456444737[54] = 0.0;
   out_6056943757456444737[55] = 0.0;
   out_6056943757456444737[56] = 0.0;
   out_6056943757456444737[57] = 0.0;
   out_6056943757456444737[58] = 0.0;
   out_6056943757456444737[59] = 0.0;
   out_6056943757456444737[60] = 1.0;
   out_6056943757456444737[61] = 0.0;
   out_6056943757456444737[62] = 0.0;
   out_6056943757456444737[63] = 0.0;
   out_6056943757456444737[64] = 0.0;
   out_6056943757456444737[65] = 0.0;
   out_6056943757456444737[66] = 0.0;
   out_6056943757456444737[67] = 0.0;
   out_6056943757456444737[68] = 0.0;
   out_6056943757456444737[69] = 0.0;
   out_6056943757456444737[70] = 1.0;
   out_6056943757456444737[71] = 0.0;
   out_6056943757456444737[72] = 0.0;
   out_6056943757456444737[73] = 0.0;
   out_6056943757456444737[74] = 0.0;
   out_6056943757456444737[75] = 0.0;
   out_6056943757456444737[76] = 0.0;
   out_6056943757456444737[77] = 0.0;
   out_6056943757456444737[78] = 0.0;
   out_6056943757456444737[79] = 0.0;
   out_6056943757456444737[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_705784528218461978) {
   out_705784528218461978[0] = state[0];
   out_705784528218461978[1] = state[1];
   out_705784528218461978[2] = state[2];
   out_705784528218461978[3] = state[3];
   out_705784528218461978[4] = state[4];
   out_705784528218461978[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_705784528218461978[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_705784528218461978[7] = state[7];
   out_705784528218461978[8] = state[8];
}
void F_fun(double *state, double dt, double *out_8947584327419905805) {
   out_8947584327419905805[0] = 1;
   out_8947584327419905805[1] = 0;
   out_8947584327419905805[2] = 0;
   out_8947584327419905805[3] = 0;
   out_8947584327419905805[4] = 0;
   out_8947584327419905805[5] = 0;
   out_8947584327419905805[6] = 0;
   out_8947584327419905805[7] = 0;
   out_8947584327419905805[8] = 0;
   out_8947584327419905805[9] = 0;
   out_8947584327419905805[10] = 1;
   out_8947584327419905805[11] = 0;
   out_8947584327419905805[12] = 0;
   out_8947584327419905805[13] = 0;
   out_8947584327419905805[14] = 0;
   out_8947584327419905805[15] = 0;
   out_8947584327419905805[16] = 0;
   out_8947584327419905805[17] = 0;
   out_8947584327419905805[18] = 0;
   out_8947584327419905805[19] = 0;
   out_8947584327419905805[20] = 1;
   out_8947584327419905805[21] = 0;
   out_8947584327419905805[22] = 0;
   out_8947584327419905805[23] = 0;
   out_8947584327419905805[24] = 0;
   out_8947584327419905805[25] = 0;
   out_8947584327419905805[26] = 0;
   out_8947584327419905805[27] = 0;
   out_8947584327419905805[28] = 0;
   out_8947584327419905805[29] = 0;
   out_8947584327419905805[30] = 1;
   out_8947584327419905805[31] = 0;
   out_8947584327419905805[32] = 0;
   out_8947584327419905805[33] = 0;
   out_8947584327419905805[34] = 0;
   out_8947584327419905805[35] = 0;
   out_8947584327419905805[36] = 0;
   out_8947584327419905805[37] = 0;
   out_8947584327419905805[38] = 0;
   out_8947584327419905805[39] = 0;
   out_8947584327419905805[40] = 1;
   out_8947584327419905805[41] = 0;
   out_8947584327419905805[42] = 0;
   out_8947584327419905805[43] = 0;
   out_8947584327419905805[44] = 0;
   out_8947584327419905805[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_8947584327419905805[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_8947584327419905805[47] = -dt*stiffness_front*state[0]/state[1];
   out_8947584327419905805[48] = -dt*stiffness_front*state[0]/state[1];
   out_8947584327419905805[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_8947584327419905805[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_8947584327419905805[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_8947584327419905805[52] = dt*stiffness_front*state[0]/state[1];
   out_8947584327419905805[53] = -9.8100000000000005*dt;
   out_8947584327419905805[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_8947584327419905805[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_8947584327419905805[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8947584327419905805[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8947584327419905805[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_8947584327419905805[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_8947584327419905805[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_8947584327419905805[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8947584327419905805[62] = 0;
   out_8947584327419905805[63] = 0;
   out_8947584327419905805[64] = 0;
   out_8947584327419905805[65] = 0;
   out_8947584327419905805[66] = 0;
   out_8947584327419905805[67] = 0;
   out_8947584327419905805[68] = 0;
   out_8947584327419905805[69] = 0;
   out_8947584327419905805[70] = 1;
   out_8947584327419905805[71] = 0;
   out_8947584327419905805[72] = 0;
   out_8947584327419905805[73] = 0;
   out_8947584327419905805[74] = 0;
   out_8947584327419905805[75] = 0;
   out_8947584327419905805[76] = 0;
   out_8947584327419905805[77] = 0;
   out_8947584327419905805[78] = 0;
   out_8947584327419905805[79] = 0;
   out_8947584327419905805[80] = 1;
}
void h_25(double *state, double *unused, double *out_2254220722034703808) {
   out_2254220722034703808[0] = state[6];
}
void H_25(double *state, double *unused, double *out_3196612090340869642) {
   out_3196612090340869642[0] = 0;
   out_3196612090340869642[1] = 0;
   out_3196612090340869642[2] = 0;
   out_3196612090340869642[3] = 0;
   out_3196612090340869642[4] = 0;
   out_3196612090340869642[5] = 0;
   out_3196612090340869642[6] = 1;
   out_3196612090340869642[7] = 0;
   out_3196612090340869642[8] = 0;
}
void h_24(double *state, double *unused, double *out_271697475624632785) {
   out_271697475624632785[0] = state[4];
   out_271697475624632785[1] = state[5];
}
void H_24(double *state, double *unused, double *out_1023962491335370076) {
   out_1023962491335370076[0] = 0;
   out_1023962491335370076[1] = 0;
   out_1023962491335370076[2] = 0;
   out_1023962491335370076[3] = 0;
   out_1023962491335370076[4] = 1;
   out_1023962491335370076[5] = 0;
   out_1023962491335370076[6] = 0;
   out_1023962491335370076[7] = 0;
   out_1023962491335370076[8] = 0;
   out_1023962491335370076[9] = 0;
   out_1023962491335370076[10] = 0;
   out_1023962491335370076[11] = 0;
   out_1023962491335370076[12] = 0;
   out_1023962491335370076[13] = 0;
   out_1023962491335370076[14] = 1;
   out_1023962491335370076[15] = 0;
   out_1023962491335370076[16] = 0;
   out_1023962491335370076[17] = 0;
}
void h_30(double *state, double *unused, double *out_4185794200589335996) {
   out_4185794200589335996[0] = state[4];
}
void H_30(double *state, double *unused, double *out_3067273143197629572) {
   out_3067273143197629572[0] = 0;
   out_3067273143197629572[1] = 0;
   out_3067273143197629572[2] = 0;
   out_3067273143197629572[3] = 0;
   out_3067273143197629572[4] = 1;
   out_3067273143197629572[5] = 0;
   out_3067273143197629572[6] = 0;
   out_3067273143197629572[7] = 0;
   out_3067273143197629572[8] = 0;
}
void h_26(double *state, double *unused, double *out_2826166669579966168) {
   out_2826166669579966168[0] = state[7];
}
void H_26(double *state, double *unused, double *out_544891228533186582) {
   out_544891228533186582[0] = 0;
   out_544891228533186582[1] = 0;
   out_544891228533186582[2] = 0;
   out_544891228533186582[3] = 0;
   out_544891228533186582[4] = 0;
   out_544891228533186582[5] = 0;
   out_544891228533186582[6] = 0;
   out_544891228533186582[7] = 1;
   out_544891228533186582[8] = 0;
}
void h_27(double *state, double *unused, double *out_8002831971529567978) {
   out_8002831971529567978[0] = state[3];
}
void H_27(double *state, double *unused, double *out_892509831397204661) {
   out_892509831397204661[0] = 0;
   out_892509831397204661[1] = 0;
   out_892509831397204661[2] = 0;
   out_892509831397204661[3] = 1;
   out_892509831397204661[4] = 0;
   out_892509831397204661[5] = 0;
   out_892509831397204661[6] = 0;
   out_892509831397204661[7] = 0;
   out_892509831397204661[8] = 0;
}
void h_29(double *state, double *unused, double *out_1729836553144526340) {
   out_1729836553144526340[0] = state[1];
}
void H_29(double *state, double *unused, double *out_820852895472346372) {
   out_820852895472346372[0] = 0;
   out_820852895472346372[1] = 1;
   out_820852895472346372[2] = 0;
   out_820852895472346372[3] = 0;
   out_820852895472346372[4] = 0;
   out_820852895472346372[5] = 0;
   out_820852895472346372[6] = 0;
   out_820852895472346372[7] = 0;
   out_820852895472346372[8] = 0;
}
void h_28(double *state, double *unused, double *out_7332927978418735539) {
   out_7332927978418735539[0] = state[0];
}
void H_28(double *state, double *unused, double *out_1142777376092979879) {
   out_1142777376092979879[0] = 1;
   out_1142777376092979879[1] = 0;
   out_1142777376092979879[2] = 0;
   out_1142777376092979879[3] = 0;
   out_1142777376092979879[4] = 0;
   out_1142777376092979879[5] = 0;
   out_1142777376092979879[6] = 0;
   out_1142777376092979879[7] = 0;
   out_1142777376092979879[8] = 0;
}
void h_31(double *state, double *unused, double *out_362684964594470021) {
   out_362684964594470021[0] = state[8];
}
void H_31(double *state, double *unused, double *out_3227258052217830070) {
   out_3227258052217830070[0] = 0;
   out_3227258052217830070[1] = 0;
   out_3227258052217830070[2] = 0;
   out_3227258052217830070[3] = 0;
   out_3227258052217830070[4] = 0;
   out_3227258052217830070[5] = 0;
   out_3227258052217830070[6] = 0;
   out_3227258052217830070[7] = 0;
   out_3227258052217830070[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_5338539537467249660) {
  err_fun(nom_x, delta_x, out_5338539537467249660);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_9051106561155768401) {
  inv_err_fun(nom_x, true_x, out_9051106561155768401);
}
void car_H_mod_fun(double *state, double *out_6056943757456444737) {
  H_mod_fun(state, out_6056943757456444737);
}
void car_f_fun(double *state, double dt, double *out_705784528218461978) {
  f_fun(state,  dt, out_705784528218461978);
}
void car_F_fun(double *state, double dt, double *out_8947584327419905805) {
  F_fun(state,  dt, out_8947584327419905805);
}
void car_h_25(double *state, double *unused, double *out_2254220722034703808) {
  h_25(state, unused, out_2254220722034703808);
}
void car_H_25(double *state, double *unused, double *out_3196612090340869642) {
  H_25(state, unused, out_3196612090340869642);
}
void car_h_24(double *state, double *unused, double *out_271697475624632785) {
  h_24(state, unused, out_271697475624632785);
}
void car_H_24(double *state, double *unused, double *out_1023962491335370076) {
  H_24(state, unused, out_1023962491335370076);
}
void car_h_30(double *state, double *unused, double *out_4185794200589335996) {
  h_30(state, unused, out_4185794200589335996);
}
void car_H_30(double *state, double *unused, double *out_3067273143197629572) {
  H_30(state, unused, out_3067273143197629572);
}
void car_h_26(double *state, double *unused, double *out_2826166669579966168) {
  h_26(state, unused, out_2826166669579966168);
}
void car_H_26(double *state, double *unused, double *out_544891228533186582) {
  H_26(state, unused, out_544891228533186582);
}
void car_h_27(double *state, double *unused, double *out_8002831971529567978) {
  h_27(state, unused, out_8002831971529567978);
}
void car_H_27(double *state, double *unused, double *out_892509831397204661) {
  H_27(state, unused, out_892509831397204661);
}
void car_h_29(double *state, double *unused, double *out_1729836553144526340) {
  h_29(state, unused, out_1729836553144526340);
}
void car_H_29(double *state, double *unused, double *out_820852895472346372) {
  H_29(state, unused, out_820852895472346372);
}
void car_h_28(double *state, double *unused, double *out_7332927978418735539) {
  h_28(state, unused, out_7332927978418735539);
}
void car_H_28(double *state, double *unused, double *out_1142777376092979879) {
  H_28(state, unused, out_1142777376092979879);
}
void car_h_31(double *state, double *unused, double *out_362684964594470021) {
  h_31(state, unused, out_362684964594470021);
}
void car_H_31(double *state, double *unused, double *out_3227258052217830070) {
  H_31(state, unused, out_3227258052217830070);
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
