#if defined _toys_system_included
    #endinput
#endif
#define _toys_system_included

#if !defined TOY_CORE_PLUGIN
    #pragma library toys_system
#endif

// Редкости. TOY_RARITY_ANY — не реальный тир, а «любой тир» при привязке точки.
// TOY_RARITY_COUNT — количество реальных тиров (common..legendary), удобно для массивов и циклов.
// Намеренно без тега: старые плагины используют эти значения как обычные int,
// тег вызвал бы warning 213 (tag mismatch) без изменения поведения.
enum _:ToyRarity
{
    TOY_RARITY_INVALID = -2,   // внутренний sentinel: строка не является rarity-слагом
    TOY_RARITY_ANY = -1,
    TOY_RARITY_COMMON = 0,
    TOY_RARITY_RARE,
    TOY_RARITY_EPIC,
    TOY_RARITY_LEGENDARY,
    TOY_RARITY_COUNT
};

// Веса редкостей по умолчанию. Значения можно переопределить в toy_models.ini.
enum _:ToyRarityWeight
{
    TOY_RARITY_WEIGHT_COMMON = 100,
    TOY_RARITY_WEIGHT_RARE = 30,
    TOY_RARITY_WEIGHT_EPIC = 10,
    TOY_RARITY_WEIGHT_LEGENDARY = 3
};

#define TOY_MAX_LEGENDARY_PER_MAP         1

// Тип точки спавна. Не зависит от привязки к редкости.
// TOY_SPAWN_MODE_UNSET — sentinel: для парсера невалидная метка,
// для toy_update_position — «сохранить текущий тип».
enum _:ToySpawnMode
{
    TOY_SPAWN_MODE_UNSET = -1,
    TOY_SPAWN_RANDOM = 0,       // участвует в распределении toy_count / count N
    TOY_SPAWN_GUARANTEED,       // заполняется всегда, не расходует count
    TOY_SPAWN_MODE_COUNT
};

#define TOY_DEFAULT_PICKUP_SOUND    "items/gunpickup2.wav"

#define TOY_ENT_CLASSNAME           "toy_ent"

forward toy_on_pickup(id, ent, toy_idx);

forward toy_on_spawned(ent, toy_idx, pos_idx);

forward toy_on_map_spawn_complete(count);

native toy_get_toy_idx(ent);

native toy_get_name(idx, buf[], len);

native toy_get_rarity(idx);

native toy_get_model(idx, buf[], len);

native toy_get_body(idx);

native toy_get_skin(idx);

native toy_get_type_count();

native toy_get_spawned_count();

native toy_get_pos_count();

// pos_data возвращает rarity-биндинг точки спавна (TOY_RARITY_* или TOY_RARITY_ANY).
native toy_get_pos_data(pos_idx, Float:origin[3], &Float:yaw, &bound_rarity);

// toy_add_position: тип точки задаётся TOY_SPAWN_RANDOM (по умолчанию) или TOY_SPAWN_GUARANTEED.
// Возвращает индекс точки или -1 при ошибке (лимит, невалидный тип/редкость, невыполнимая гарантия).
native toy_add_position(const Float:origin[3], Float:yaw, bound_rarity = TOY_RARITY_ANY, spawn_mode = TOY_SPAWN_RANDOM);

// Тип точки спавна (TOY_SPAWN_*) или TOY_SPAWN_MODE_UNSET, если индекс вне диапазона.
native toy_get_pos_mode(pos_idx);

// Сколько точек с данным типом сохранено на текущей карте.
native toy_get_pos_count_by_mode(spawn_mode);

// Можно ли поставить точку с такими параметрами. exclude_pos исключает точку из проверки
// лимита легендарных (нужно при редактировании существующей точки, -1 = не исключать).
native bool:toy_can_set_position(bound_rarity, spawn_mode, exclude_pos = -1);

// Меняет только тип появления у существующей точки. 1 = успех.
native toy_set_pos_mode(pos_idx, spawn_mode);

native toy_remove_position(pos_idx);

native toy_update_position(pos_idx, const Float:origin[3], Float:yaw, bound_rarity, spawn_mode = TOY_SPAWN_MODE_UNSET);

native toy_save_positions();

native toy_reload_positions();

native toy_remove_entity(ent);

native toy_spawn_at_position(pos_idx);

native toy_respawn_all();

native toy_trigger_pickup(id, ent);

native toy_get_map_file_count();

native toy_set_map_file_count(count);

native toy_clear_positions();

stock toy_rarity_to_str(id, rarity, buf[], len)
{
    static const keys[TOY_RARITY_COUNT][] = {
        "TOY_RARITY_COMMON",
        "TOY_RARITY_RARE",
        "TOY_RARITY_EPIC",
        "TOY_RARITY_LEGENDARY"
    }
    new key_idx = (rarity >= TOY_RARITY_COMMON && rarity < TOY_RARITY_COUNT)
        ? rarity : TOY_RARITY_COMMON
    formatex(buf, len, "%L", id, keys[key_idx])
}
