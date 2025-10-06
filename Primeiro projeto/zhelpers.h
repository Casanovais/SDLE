//  zhelpers.h
//  Helper functions from the ØMQ Guide

#ifndef __ZHELPERS_H_INCLUDED__
#define __ZHELPERS_H_INCLUDED__

#include <zmq.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <assert.h>

//  Receive 0MQ string and convert into C string (malloc'ed)
static char *s_recv(void *socket) {
    zmq_msg_t message;
    zmq_msg_init(&message);
    if (zmq_msg_recv(&message, socket, 0) == -1)
        return NULL;
    int size = zmq_msg_size(&message);
    char *string = malloc(size + 1);
    memcpy(string, zmq_msg_data(&message), size);
    zmq_msg_close(&message);
    string[size] = 0;
    return string;
}

//  Convert C string to 0MQ string and send to socket
static int s_send(void *socket, const char *string) {
    zmq_msg_t message;
    zmq_msg_init_size(&message, strlen(string));
    memcpy(zmq_msg_data(&message), string, strlen(string));
    int rc = zmq_msg_send(&message, socket, 0);
    zmq_msg_close(&message);
    return rc;
}

//  Send a multipart message
static int s_sendmore(void *socket, const char *string) {
    zmq_msg_t message;
    zmq_msg_init_size(&message, strlen(string));
    memcpy(zmq_msg_data(&message), string, strlen(string));
    int rc = zmq_msg_send(&message, socket, ZMQ_SNDMORE);
    zmq_msg_close(&message);
    return rc;
}

#endif
