#include "player.h"

#include <nds/bios.h>
#include <nf_lib.h>
#include <stdlib.h>

#include "NEGeneral.h"
#include "utils.h"

Player::Player(float pos_x, float pos_y, float pos_z) : cam(NE_CameraCreate()) {
    NE_CameraSet(cam, pos_x, pos_y, pos_z, pos_x + 1, pos_y, pos_z, 0, 1, 0);
}

Player::~Player() { NE_CameraDelete(cam); }

void Player::use_camera() const { NE_CameraUse(cam); }
