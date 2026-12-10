#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_5218463260829883133);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2294236317829727262);
void car_H_mod_fun(double *state, double *out_2984512307514620901);
void car_f_fun(double *state, double dt, double *out_4260717911966131478);
void car_F_fun(double *state, double dt, double *out_4061780281772992483);
void car_h_25(double *state, double *unused, double *out_1331373617413788396);
void car_H_25(double *state, double *unused, double *out_7888204132699285741);
void car_h_24(double *state, double *unused, double *out_3384501163717609821);
void car_H_24(double *state, double *unused, double *out_3982968134418747774);
void car_h_30(double *state, double *unused, double *out_6129185146835099929);
void car_H_30(double *state, double *unused, double *out_3641849599518649120);
void car_h_26(double *state, double *unused, double *out_7315885659213606042);
void car_H_26(double *state, double *unused, double *out_4146700813825229517);
void car_h_27(double *state, double *unused, double *out_387863764512125961);
void car_H_27(double *state, double *unused, double *out_5816612911319074031);
void car_h_29(double *state, double *unused, double *out_663057826796631850);
void car_H_29(double *state, double *unused, double *out_7529975638188625064);
void car_h_28(double *state, double *unused, double *out_6011177752901723185);
void car_H_28(double *state, double *unused, double *out_5834369418451395978);
void car_h_31(double *state, double *unused, double *out_8251259031402742034);
void car_H_31(double *state, double *unused, double *out_7918850094576246169);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}