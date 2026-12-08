_data:
    int global_score, 100
    float global_speed, 4.5
    str game_name, "Flix"
    bool game_running, true
    str empty_name, nil

_start:
    int local_score, 25
    float local_speed, 2.5
    str player_name, "Player"
    bool is_ready, false

    outln game_name
    outln global_score
    outln global_speed
    outln game_running

    int global_score, 200
    str player_name, "Alex"
    int local_score, 50

    outln global_score
    outln player_name
    outln local_score
    outln empty_name

    exit 0
