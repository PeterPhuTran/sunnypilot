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
void car_err_fun(double *nom_x, double *delta_x, double *out_6821690999117414854);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5380612054158578746);
void car_H_mod_fun(double *state, double *out_2285836057342473338);
void car_f_fun(double *state, double dt, double *out_7644788488624866301);
void car_F_fun(double *state, double dt, double *out_4038210204519609167);
void car_h_25(double *state, double *unused, double *out_6508499602862313303);
void car_H_25(double *state, double *unused, double *out_6907352168569763899);
void car_h_24(double *state, double *unused, double *out_4749386460477930707);
void car_H_24(double *state, double *unused, double *out_9080001767575263465);
void car_h_30(double *state, double *unused, double *out_5057868210233430136);
void car_H_30(double *state, double *unused, double *out_7011695575012179519);
void car_h_26(double *state, double *unused, double *out_168039005601894811);
void car_H_26(double *state, double *unused, double *out_7797888586265731493);
void car_h_27(double *state, double *unused, double *out_8532722420035930806);
void car_H_27(double *state, double *unused, double *out_4836932263211754608);
void car_h_29(double *state, double *unused, double *out_8387202595815275835);
void car_H_29(double *state, double *unused, double *out_7521926919326571703);
void car_h_28(double *state, double *unused, double *out_8970511800771958375);
void car_H_28(double *state, double *unused, double *out_8961186882817653662);
void car_h_31(double *state, double *unused, double *out_5771130430876104010);
void car_H_31(double *state, double *unused, double *out_7171680484032380017);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}