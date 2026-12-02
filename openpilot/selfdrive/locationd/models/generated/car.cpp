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
void err_fun(double *nom_x, double *delta_x, double *out_3392632126809328250) {
   out_3392632126809328250[0] = delta_x[0] + nom_x[0];
   out_3392632126809328250[1] = delta_x[1] + nom_x[1];
   out_3392632126809328250[2] = delta_x[2] + nom_x[2];
   out_3392632126809328250[3] = delta_x[3] + nom_x[3];
   out_3392632126809328250[4] = delta_x[4] + nom_x[4];
   out_3392632126809328250[5] = delta_x[5] + nom_x[5];
   out_3392632126809328250[6] = delta_x[6] + nom_x[6];
   out_3392632126809328250[7] = delta_x[7] + nom_x[7];
   out_3392632126809328250[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2412120784647444554) {
   out_2412120784647444554[0] = -nom_x[0] + true_x[0];
   out_2412120784647444554[1] = -nom_x[1] + true_x[1];
   out_2412120784647444554[2] = -nom_x[2] + true_x[2];
   out_2412120784647444554[3] = -nom_x[3] + true_x[3];
   out_2412120784647444554[4] = -nom_x[4] + true_x[4];
   out_2412120784647444554[5] = -nom_x[5] + true_x[5];
   out_2412120784647444554[6] = -nom_x[6] + true_x[6];
   out_2412120784647444554[7] = -nom_x[7] + true_x[7];
   out_2412120784647444554[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_6052892280251248477) {
   out_6052892280251248477[0] = 1.0;
   out_6052892280251248477[1] = 0.0;
   out_6052892280251248477[2] = 0.0;
   out_6052892280251248477[3] = 0.0;
   out_6052892280251248477[4] = 0.0;
   out_6052892280251248477[5] = 0.0;
   out_6052892280251248477[6] = 0.0;
   out_6052892280251248477[7] = 0.0;
   out_6052892280251248477[8] = 0.0;
   out_6052892280251248477[9] = 0.0;
   out_6052892280251248477[10] = 1.0;
   out_6052892280251248477[11] = 0.0;
   out_6052892280251248477[12] = 0.0;
   out_6052892280251248477[13] = 0.0;
   out_6052892280251248477[14] = 0.0;
   out_6052892280251248477[15] = 0.0;
   out_6052892280251248477[16] = 0.0;
   out_6052892280251248477[17] = 0.0;
   out_6052892280251248477[18] = 0.0;
   out_6052892280251248477[19] = 0.0;
   out_6052892280251248477[20] = 1.0;
   out_6052892280251248477[21] = 0.0;
   out_6052892280251248477[22] = 0.0;
   out_6052892280251248477[23] = 0.0;
   out_6052892280251248477[24] = 0.0;
   out_6052892280251248477[25] = 0.0;
   out_6052892280251248477[26] = 0.0;
   out_6052892280251248477[27] = 0.0;
   out_6052892280251248477[28] = 0.0;
   out_6052892280251248477[29] = 0.0;
   out_6052892280251248477[30] = 1.0;
   out_6052892280251248477[31] = 0.0;
   out_6052892280251248477[32] = 0.0;
   out_6052892280251248477[33] = 0.0;
   out_6052892280251248477[34] = 0.0;
   out_6052892280251248477[35] = 0.0;
   out_6052892280251248477[36] = 0.0;
   out_6052892280251248477[37] = 0.0;
   out_6052892280251248477[38] = 0.0;
   out_6052892280251248477[39] = 0.0;
   out_6052892280251248477[40] = 1.0;
   out_6052892280251248477[41] = 0.0;
   out_6052892280251248477[42] = 0.0;
   out_6052892280251248477[43] = 0.0;
   out_6052892280251248477[44] = 0.0;
   out_6052892280251248477[45] = 0.0;
   out_6052892280251248477[46] = 0.0;
   out_6052892280251248477[47] = 0.0;
   out_6052892280251248477[48] = 0.0;
   out_6052892280251248477[49] = 0.0;
   out_6052892280251248477[50] = 1.0;
   out_6052892280251248477[51] = 0.0;
   out_6052892280251248477[52] = 0.0;
   out_6052892280251248477[53] = 0.0;
   out_6052892280251248477[54] = 0.0;
   out_6052892280251248477[55] = 0.0;
   out_6052892280251248477[56] = 0.0;
   out_6052892280251248477[57] = 0.0;
   out_6052892280251248477[58] = 0.0;
   out_6052892280251248477[59] = 0.0;
   out_6052892280251248477[60] = 1.0;
   out_6052892280251248477[61] = 0.0;
   out_6052892280251248477[62] = 0.0;
   out_6052892280251248477[63] = 0.0;
   out_6052892280251248477[64] = 0.0;
   out_6052892280251248477[65] = 0.0;
   out_6052892280251248477[66] = 0.0;
   out_6052892280251248477[67] = 0.0;
   out_6052892280251248477[68] = 0.0;
   out_6052892280251248477[69] = 0.0;
   out_6052892280251248477[70] = 1.0;
   out_6052892280251248477[71] = 0.0;
   out_6052892280251248477[72] = 0.0;
   out_6052892280251248477[73] = 0.0;
   out_6052892280251248477[74] = 0.0;
   out_6052892280251248477[75] = 0.0;
   out_6052892280251248477[76] = 0.0;
   out_6052892280251248477[77] = 0.0;
   out_6052892280251248477[78] = 0.0;
   out_6052892280251248477[79] = 0.0;
   out_6052892280251248477[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_9073398793292557711) {
   out_9073398793292557711[0] = state[0];
   out_9073398793292557711[1] = state[1];
   out_9073398793292557711[2] = state[2];
   out_9073398793292557711[3] = state[3];
   out_9073398793292557711[4] = state[4];
   out_9073398793292557711[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_9073398793292557711[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_9073398793292557711[7] = state[7];
   out_9073398793292557711[8] = state[8];
}
void F_fun(double *state, double dt, double *out_6147280223985413399) {
   out_6147280223985413399[0] = 1;
   out_6147280223985413399[1] = 0;
   out_6147280223985413399[2] = 0;
   out_6147280223985413399[3] = 0;
   out_6147280223985413399[4] = 0;
   out_6147280223985413399[5] = 0;
   out_6147280223985413399[6] = 0;
   out_6147280223985413399[7] = 0;
   out_6147280223985413399[8] = 0;
   out_6147280223985413399[9] = 0;
   out_6147280223985413399[10] = 1;
   out_6147280223985413399[11] = 0;
   out_6147280223985413399[12] = 0;
   out_6147280223985413399[13] = 0;
   out_6147280223985413399[14] = 0;
   out_6147280223985413399[15] = 0;
   out_6147280223985413399[16] = 0;
   out_6147280223985413399[17] = 0;
   out_6147280223985413399[18] = 0;
   out_6147280223985413399[19] = 0;
   out_6147280223985413399[20] = 1;
   out_6147280223985413399[21] = 0;
   out_6147280223985413399[22] = 0;
   out_6147280223985413399[23] = 0;
   out_6147280223985413399[24] = 0;
   out_6147280223985413399[25] = 0;
   out_6147280223985413399[26] = 0;
   out_6147280223985413399[27] = 0;
   out_6147280223985413399[28] = 0;
   out_6147280223985413399[29] = 0;
   out_6147280223985413399[30] = 1;
   out_6147280223985413399[31] = 0;
   out_6147280223985413399[32] = 0;
   out_6147280223985413399[33] = 0;
   out_6147280223985413399[34] = 0;
   out_6147280223985413399[35] = 0;
   out_6147280223985413399[36] = 0;
   out_6147280223985413399[37] = 0;
   out_6147280223985413399[38] = 0;
   out_6147280223985413399[39] = 0;
   out_6147280223985413399[40] = 1;
   out_6147280223985413399[41] = 0;
   out_6147280223985413399[42] = 0;
   out_6147280223985413399[43] = 0;
   out_6147280223985413399[44] = 0;
   out_6147280223985413399[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_6147280223985413399[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_6147280223985413399[47] = -dt*stiffness_front*state[0]/state[1];
   out_6147280223985413399[48] = -dt*stiffness_front*state[0]/state[1];
   out_6147280223985413399[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_6147280223985413399[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_6147280223985413399[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_6147280223985413399[52] = dt*stiffness_front*state[0]/state[1];
   out_6147280223985413399[53] = -9.8100000000000005*dt;
   out_6147280223985413399[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_6147280223985413399[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_6147280223985413399[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6147280223985413399[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6147280223985413399[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_6147280223985413399[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_6147280223985413399[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_6147280223985413399[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6147280223985413399[62] = 0;
   out_6147280223985413399[63] = 0;
   out_6147280223985413399[64] = 0;
   out_6147280223985413399[65] = 0;
   out_6147280223985413399[66] = 0;
   out_6147280223985413399[67] = 0;
   out_6147280223985413399[68] = 0;
   out_6147280223985413399[69] = 0;
   out_6147280223985413399[70] = 1;
   out_6147280223985413399[71] = 0;
   out_6147280223985413399[72] = 0;
   out_6147280223985413399[73] = 0;
   out_6147280223985413399[74] = 0;
   out_6147280223985413399[75] = 0;
   out_6147280223985413399[76] = 0;
   out_6147280223985413399[77] = 0;
   out_6147280223985413399[78] = 0;
   out_6147280223985413399[79] = 0;
   out_6147280223985413399[80] = 1;
}
void h_25(double *state, double *unused, double *out_5764107788253792210) {
   out_5764107788253792210[0] = state[6];
}
void H_25(double *state, double *unused, double *out_6558226722451545189) {
   out_6558226722451545189[0] = 0;
   out_6558226722451545189[1] = 0;
   out_6558226722451545189[2] = 0;
   out_6558226722451545189[3] = 0;
   out_6558226722451545189[4] = 0;
   out_6558226722451545189[5] = 0;
   out_6558226722451545189[6] = 1;
   out_6558226722451545189[7] = 0;
   out_6558226722451545189[8] = 0;
}
void h_24(double *state, double *unused, double *out_7078883566614115640) {
   out_7078883566614115640[0] = state[4];
   out_7078883566614115640[1] = state[5];
}
void H_24(double *state, double *unused, double *out_4829363603274231120) {
   out_4829363603274231120[0] = 0;
   out_4829363603274231120[1] = 0;
   out_4829363603274231120[2] = 0;
   out_4829363603274231120[3] = 0;
   out_4829363603274231120[4] = 1;
   out_4829363603274231120[5] = 0;
   out_4829363603274231120[6] = 0;
   out_4829363603274231120[7] = 0;
   out_4829363603274231120[8] = 0;
   out_4829363603274231120[9] = 0;
   out_4829363603274231120[10] = 0;
   out_4829363603274231120[11] = 0;
   out_4829363603274231120[12] = 0;
   out_4829363603274231120[13] = 0;
   out_4829363603274231120[14] = 1;
   out_4829363603274231120[15] = 0;
   out_4829363603274231120[16] = 0;
   out_4829363603274231120[17] = 0;
}
void h_30(double *state, double *unused, double *out_5909627612474447181) {
   out_5909627612474447181[0] = state[4];
}
void H_30(double *state, double *unused, double *out_4971827009766389672) {
   out_4971827009766389672[0] = 0;
   out_4971827009766389672[1] = 0;
   out_4971827009766389672[2] = 0;
   out_4971827009766389672[3] = 0;
   out_4971827009766389672[4] = 1;
   out_4971827009766389672[5] = 0;
   out_4971827009766389672[6] = 0;
   out_4971827009766389672[7] = 0;
   out_4971827009766389672[8] = 0;
}
void h_26(double *state, double *unused, double *out_752941123093433680) {
   out_752941123093433680[0] = state[7];
}
void H_26(double *state, double *unused, double *out_8583991381497205826) {
   out_8583991381497205826[0] = 0;
   out_8583991381497205826[1] = 0;
   out_8583991381497205826[2] = 0;
   out_8583991381497205826[3] = 0;
   out_8583991381497205826[4] = 0;
   out_8583991381497205826[5] = 0;
   out_8583991381497205826[6] = 0;
   out_8583991381497205826[7] = 1;
   out_8583991381497205826[8] = 0;
}
void h_27(double *state, double *unused, double *out_7680963017794913761) {
   out_7680963017794913761[0] = state[3];
}
void H_27(double *state, double *unused, double *out_7146590321566814583) {
   out_7146590321566814583[0] = 0;
   out_7146590321566814583[1] = 0;
   out_7146590321566814583[2] = 0;
   out_7146590321566814583[3] = 1;
   out_7146590321566814583[4] = 0;
   out_7146590321566814583[5] = 0;
   out_7146590321566814583[6] = 0;
   out_7146590321566814583[7] = 0;
   out_7146590321566814583[8] = 0;
}
void h_29(double *state, double *unused, double *out_9131594410423796928) {
   out_9131594410423796928[0] = state[1];
}
void H_29(double *state, double *unused, double *out_4461595665451997488) {
   out_4461595665451997488[0] = 0;
   out_4461595665451997488[1] = 1;
   out_4461595665451997488[2] = 0;
   out_4461595665451997488[3] = 0;
   out_4461595665451997488[4] = 0;
   out_4461595665451997488[5] = 0;
   out_4461595665451997488[6] = 0;
   out_4461595665451997488[7] = 0;
   out_4461595665451997488[8] = 0;
}
void h_28(double *state, double *unused, double *out_7953228952644784472) {
   out_7953228952644784472[0] = state[0];
}
void H_28(double *state, double *unused, double *out_8902749391188023554) {
   out_8902749391188023554[0] = 1;
   out_8902749391188023554[1] = 0;
   out_8902749391188023554[2] = 0;
   out_8902749391188023554[3] = 0;
   out_8902749391188023554[4] = 0;
   out_8902749391188023554[5] = 0;
   out_8902749391188023554[6] = 0;
   out_8902749391188023554[7] = 0;
   out_8902749391188023554[8] = 0;
}
void h_31(double *state, double *unused, double *out_2126658259999769860) {
   out_2126658259999769860[0] = state[8];
}
void H_31(double *state, double *unused, double *out_6588872684328505617) {
   out_6588872684328505617[0] = 0;
   out_6588872684328505617[1] = 0;
   out_6588872684328505617[2] = 0;
   out_6588872684328505617[3] = 0;
   out_6588872684328505617[4] = 0;
   out_6588872684328505617[5] = 0;
   out_6588872684328505617[6] = 0;
   out_6588872684328505617[7] = 0;
   out_6588872684328505617[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_3392632126809328250) {
  err_fun(nom_x, delta_x, out_3392632126809328250);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2412120784647444554) {
  inv_err_fun(nom_x, true_x, out_2412120784647444554);
}
void car_H_mod_fun(double *state, double *out_6052892280251248477) {
  H_mod_fun(state, out_6052892280251248477);
}
void car_f_fun(double *state, double dt, double *out_9073398793292557711) {
  f_fun(state,  dt, out_9073398793292557711);
}
void car_F_fun(double *state, double dt, double *out_6147280223985413399) {
  F_fun(state,  dt, out_6147280223985413399);
}
void car_h_25(double *state, double *unused, double *out_5764107788253792210) {
  h_25(state, unused, out_5764107788253792210);
}
void car_H_25(double *state, double *unused, double *out_6558226722451545189) {
  H_25(state, unused, out_6558226722451545189);
}
void car_h_24(double *state, double *unused, double *out_7078883566614115640) {
  h_24(state, unused, out_7078883566614115640);
}
void car_H_24(double *state, double *unused, double *out_4829363603274231120) {
  H_24(state, unused, out_4829363603274231120);
}
void car_h_30(double *state, double *unused, double *out_5909627612474447181) {
  h_30(state, unused, out_5909627612474447181);
}
void car_H_30(double *state, double *unused, double *out_4971827009766389672) {
  H_30(state, unused, out_4971827009766389672);
}
void car_h_26(double *state, double *unused, double *out_752941123093433680) {
  h_26(state, unused, out_752941123093433680);
}
void car_H_26(double *state, double *unused, double *out_8583991381497205826) {
  H_26(state, unused, out_8583991381497205826);
}
void car_h_27(double *state, double *unused, double *out_7680963017794913761) {
  h_27(state, unused, out_7680963017794913761);
}
void car_H_27(double *state, double *unused, double *out_7146590321566814583) {
  H_27(state, unused, out_7146590321566814583);
}
void car_h_29(double *state, double *unused, double *out_9131594410423796928) {
  h_29(state, unused, out_9131594410423796928);
}
void car_H_29(double *state, double *unused, double *out_4461595665451997488) {
  H_29(state, unused, out_4461595665451997488);
}
void car_h_28(double *state, double *unused, double *out_7953228952644784472) {
  h_28(state, unused, out_7953228952644784472);
}
void car_H_28(double *state, double *unused, double *out_8902749391188023554) {
  H_28(state, unused, out_8902749391188023554);
}
void car_h_31(double *state, double *unused, double *out_2126658259999769860) {
  h_31(state, unused, out_2126658259999769860);
}
void car_H_31(double *state, double *unused, double *out_6588872684328505617) {
  H_31(state, unused, out_6588872684328505617);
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
