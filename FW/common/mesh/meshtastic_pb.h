#ifndef _MESHTASTIC_PB_H_
#define _MESHTASTIC_PB_H_

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include "pb_functions.h"
#include "mesh_types.h"



//double MeshPosition_latitude(void);
//double MeshPosition_longitude(void);
bool meshDecodePosition(const uint8_t *buf, uint16_t len, MeshPosition_t *out);



bool meshDecodeUser(const uint8_t *buf, uint16_t len, MeshUserInfo_t *out);

// ─── Telemetry (Device Metrics subset) ─────────────────────────────────────────

typedef struct
{
  uint32_t battery_level;      // 0-100       (varint, field 1)
  float    voltage;            //             (float, field 2)
  float    channel_utilization; //            (float, field 3)
  float    air_util_tx;        //             (float, field 4)
  uint32_t uptime_seconds;     //             (varint, field 5)
}MeshDeviceMetrics_t;

typedef struct
{
  uint32_t          time;      // Unix epoch  (fixed32, field 1)
  bool              has_device_metrics;
  MeshDeviceMetrics_t device_metrics;
}MeshTelemetry_t;

typedef struct
{
  char buf[256];
	uint8_t len;
}MeshTextMessage_t;

bool meshDecodeTextMessage(const uint8_t *buf,uint16_t len,MeshTextMessage_t *out);
bool meshDecodeDeviceMetrics(const uint8_t *buf, uint16_t len,MeshDeviceMetrics_t *out);
bool meshDecodeTelemetry(const uint8_t *buf, uint16_t len, MeshTelemetry_t *out);

//bool meshDecodeDeviceMetrics(const uint8_t *buf,MeshDeviceMetrics_t *out);
//bool meshDecodeTelemetry(const uint8_t *buf,MeshTelemetry_t *out);

/**
 * Encode a meshtastic.Data protobuf.
 * Returns encoded length, or 0 on failure.
 */
uint16_t meshEncodeData(uint8_t *buf, uint16_t capacity,
                                     MeshPortNum_t portnum,
                                     const uint8_t *payload, uint16_t payload_len,
                                     bool want_response,
                                     bool ok_to_mqtt);

/**
 * Encode a meshtastic.User protobuf.
 * Fields match meshDecodeUser: 1=id, 2=long_name, 3=short_name, 5=hw_model, 8=public_key.
 * Returns encoded length, or 0 on failure.
 */
uint16_t meshEncodeUser(uint8_t *buf, uint16_t capacity,
                                     const char *id, const char *long_name,
                                     const char *short_name, uint16_t hw_model,
                                     const uint8_t *public_key,
                                     uint8_t public_key_len,uint8_t role);
																		 
uint16_t meshEncodePosition(uint8_t *buf, uint16_t capacity,int32_t  latitude_i,int32_t  longitude_i, int32_t  altitude,
														uint32_t time,uint32_t altitude_hae,uint32_t precision_bits);
																		 
																		 
typedef struct 
{
	bool has_error;
	MeshRoutingError_t error;
}MeshRouting_t;  

bool meshDecodeRouting(const uint8_t* buf, size_t len, MeshRouting_t* out);
uint16_t meshEncodeRouting(uint8_t* buf, size_t cap, const MeshRouting_t* r); 
                                     
#endif
