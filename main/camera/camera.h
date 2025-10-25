#pragma once

#include "main.h"

typedef struct
{
	bool connected;
	int sock;
	uint32_t total_rev;
	uint32_t total_sent;
	uint32_t total_frame;
	uint32_t frame_size;
	uint32_t frame_r_size;
}CAMERA_OBJ;

extern CAMERA_OBJ camera_obj;
extern void* camera_frame_buffer;
void camera_init();
void camera_connect();
void camera_disconnect();