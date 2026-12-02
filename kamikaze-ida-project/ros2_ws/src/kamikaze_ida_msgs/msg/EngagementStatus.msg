# Kamikaze IDA - Angajman Durumu
# Hedef takip ve saldırı durumu

std_msgs/Header header

# Araç ve hedef
uint8 vehicle_id
uint32 target_id

# Angajman durumu
uint8 STATE_IDLE = 0
uint8 STATE_SEARCHING = 1
uint8 STATE_TRACKING = 2
uint8 STATE_APPROACHING = 3
uint8 STATE_TERMINAL = 4
uint8 STATE_IMPACT = 5
uint8 STATE_ABORTED = 6
uint8 STATE_LOST_TRACK = 7
uint8 engagement_state

# Mesafe ve zaman
float32 range_to_target       # Metre
float32 bearing_to_target     # Derece
float32 time_to_impact        # Saniye
float32 closing_velocity      # m/s

# Güven
float32 track_confidence      # 0-1
float32 guidance_confidence   # 0-1

# Silah durumu
uint8 WEAPON_SAFE = 0
uint8 WEAPON_ARMED = 1
uint8 WEAPON_TERMINAL = 2
uint8 WEAPON_DETONATED = 3
uint8 weapon_status

# Terminal faz bilgisi
bool terminal_phase_active
float32 predicted_miss_distance
