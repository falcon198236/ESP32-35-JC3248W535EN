#include "camera.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>  // For close()
#include "lwip/sockets.h"
#include "ui/ui-camera.h"
CAMERA_OBJ camera_obj;
void* camera_frame_buffer;

// TCP Client Task
void camera_client_task(void *param) {
	struct sockaddr_in server_addr;
	char rx_buffer[256];
	int sock;
	memset(&camera_obj, 0, sizeof(CAMERA_OBJ));
	// Create socket
	sock = socket(AF_INET, SOCK_STREAM, 0);
	if (sock < 0) {
		ESP_LOGE(TAG, "Socket creation failed");
		vTaskDelete(NULL);
		return;
	}

	// Set up server address structure
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(systemconfig.camera.stream_port);
	inet_pton(AF_INET, (const char*)systemconfig.camera.server_ip, &server_addr.sin_addr.s_addr);

	// Connect to the server
	if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
		ESP_LOGE(TAG, "Connection failed");
		close(sock);
		vTaskDelete(NULL);
		return;
	}
	camera_obj.connected = true;
	camera_obj.sock = sock; 
	
	// Set a 5-second timeout for the receive operation
	struct timeval timeout;
	timeout.tv_sec = 5;
	timeout.tv_usec = 0;
	setsockopt(sock, SOL_SOCKET, SO_RCVBUF, &timeout, sizeof(timeout));
	bool frame_start = false;
	int frame_size = 0;
	int loaded_frame_size = 0;
	int offset = 0;
	// Continuous communication loop
	while (camera_obj.connected) {
		// Receive data from the server
		int len = recv(sock, rx_buffer, sizeof(rx_buffer) - 1, 0);
		if (len <= 0) {
			ESP_LOGE(TAG, "Receive failed");
			break;
		}
		else {
			rx_buffer[len] = '\0'; // Null-terminate the received string
			char* endpos = strstr(rx_buffer, "--frame--end--");
			if (endpos)
			{
				int size = endpos - rx_buffer;
				if (size > 0)
				{
					memcpy(camera_frame_buffer + offset, rx_buffer, size - 1);
					offset += size;
				}
				offset--;
				// comleted frame;
				camera_obj.total_frame++;
				camera_obj.frame_r_size = offset;
				if (camera_obj.frame_r_size == camera_obj.frame_size)
					ui_camera_update_frame();
				
				offset = 0;
				
			}
			else
			{	
				char* firstpos = strstr(rx_buffer, "--frame--start--");
				if (firstpos)
				{
					char *newline = strchr(firstpos, '\n');
					*newline = '\0';
					offset = 0;
					loaded_frame_size += len;
					camera_obj.frame_size = atoi(firstpos + 16);
					frame_size = camera_obj.frame_size;
					loaded_frame_size = 0;
					int size = len - (newline - rx_buffer);
					if (size > 0) {
						memcpy(camera_frame_buffer, newline + 1, size);
						offset += size;
					}
					
				}
				else
				{
					memcpy(camera_frame_buffer, rx_buffer, len);
					offset += len;
				}
				
			}
			camera_obj.total_rev = len;
		}
		
		// Wait for a short period before sending the next request
		vTaskDelay(1 / portTICK_PERIOD_MS); // 1 second delay
	}

	// Close the socket
	close(sock);
	vTaskDelete(NULL);
	camera_obj.connected = false;
	return;
}
void camera_init()
{
	memset(&camera_obj, 0, sizeof(CAMERA_OBJ));
	camera_frame_buffer = heap_caps_malloc(SCREEN_WIDTH * SCREEN_WIDTH * 2, MALLOC_CAP_SPIRAM);
}

void camera_connect()
{
	if (camera_obj.connected) return;
	xTaskCreate(camera_client_task, "camera_client_task", 2048, NULL, 5, NULL);
}
void camera_disconnect()
{
	if (!camera_obj.connected) return;
	close(camera_obj.sock);
	camera_obj.sock = 0;
	camera_obj.connected = false;
}