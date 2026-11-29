#if defined _toys_system_included
    #endinput
#endif
#define _toys_system_included

#if !defined TOY_CORE_PLUGIN
    #pragma library toys_system
#endif

// Редкости. TOY_RARITY_ANY — не реальный тир, а «любой тир» при привязке точки.
// Тег ToyRarity намеренно включён: компилятор ловит передачу обычного int или
// значения другого enum через warning 213 (tag mismatch). Это осознанный
// source-breaking change для внешних плагинов; имена и числовые значения
// всех старых констант сохранены.
enum ToyRarity
{
    TOY_RARITY_INVALID = -2,   // внутренний sentinel: строка не является rarity-слагом
    TOY_RARITY_ANY = -1,
    TOY_RARITY_COMMON = 0,
    TOY_RARITY_RARE,
    TOY_RARITY_EPIC,
    TOY_RARITY_LEGENDARY
};

// Количество реальных тиров (common..legendary). Отдельный untagged enum,
// чтобы его можно было использовать как размер массива и границу цикла без каста.
enum _:ToyRarityCount
{
    TOY_RARITY_COUNT = 4
};

// Веса редкостей по умолчанию. Значения можно переопределить в toy_models.ini.
// Намеренно без тега: это конфигурационные числа, а не значения типа ToyRarity.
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
enum ToySpawnMode
{
    TOY_SPAWN_MODE_UNSET = -1,
    TOY_SPAWN_RANDOM = 0,       // участвует в распределении toy_count / count N
    TOY_SPAWN_GUARANTEED        // заполняется всегда, не расходует count
};

// Количество режимов спавна (random..guaranteed), untagged — для границ.
enum _:ToySpawnModeCount
{
    TOY_SPAWN_MODE_COUNT = 2
};

#define TOY_DEFAULT_PICKUP_SOUND    "items/gunpickup2.wav"

#define TOY_ENT_CLASSNAME           "toy_ent"

forward toy_on_pickup(id, ent, toy_idx);

forward toy_on_spawned(ent, toy_idx, pos_idx);

forward toy_on_map_spawn_complete(count);

native toy_get_toy_idx(ent);

native toy_get_name(idx, buf[], len);

native ToyRarity:toy_get_rarity(idx);

native toy_get_model(idx, buf[], len);

native toy_get_body(idx);

native toy_get_skin(idx);

native toy_get_type_count();

native toy_get_spawned_count();

native toy_get_pos_count();

// pos_data возвращает rarity-биндинг точки спавна (TOY_RARITY_* или TOY_RARITY_ANY).
native toy_get_pos_data(pos_idx, Float:origin[3], &Float:yaw, &ToyRarity:bound_rarity);

// toy_add_position: тип точки задаётся TOY_SPAWN_RANDOM (по умолчанию) или TOY_SPAWN_GUARANTEED.
// Возвращает индекс точки или -1 при ошибке (лимит, невалидный тип/редкость, невыполнимая гарантия).
native toy_add_position(const Float:origin[3], Float:yaw, ToyRarity:bound_rarity = TOY_RARITY_ANY, ToySpawnMode:spawn_mode = TOY_SPAWN_RANDOM);

// Тип точки спавна (TOY_SPAWN_*) или TOY_SPAWN_MODE_UNSET, если индекс вне диапазона.
native ToySpawnMode:toy_get_pos_mode(pos_idx);

// Сколько точек с данным типом сохранено на текущей карте.
native toy_get_pos_count_by_mode(ToySpawnMode:spawn_mode);

// Можно ли поставить точку с такими параметрами. exclude_pos исключает точку из проверки
// лимита легендарных (нужно при редактировании существующей точки, -1 = не исключать).
native bool:toy_can_set_position(ToyRarity:bound_rarity, ToySpawnMode:spawn_mode, exclude_pos = -1);

// Меняет только тип появления у существующей точки. 1 = успех.
native toy_set_pos_mode(pos_idx, ToySpawnMode:spawn_mode);

native toy_remove_position(pos_idx);

native toy_update_position(pos_idx, const Float:origin[3], Float:yaw, ToyRarity:bound_rarity, ToySpawnMode:spawn_mode = TOY_SPAWN_MODE_UNSET);

native toy_save_positions();

native toy_reload_positions();

native toy_remove_entity(ent);

native toy_spawn_at_position(pos_idx);

native toy_respawn_all();

native toy_trigger_pickup(id, ent);

native toy_get_map_file_count();

native toy_set_map_file_count(count);

native toy_clear_positions();

stock toy_rarity_to_str(id, ToyRarity:rarity, buf[], len)
{
    static const keys[TOY_RARITY_COUNT][] = {
        "TOY_RARITY_COMMON",
        "TOY_RARITY_RARE",
        "TOY_RARITY_EPIC",
        "TOY_RARITY_LEGENDARY"
    }
    new ToyRarity:key_idx = (rarity >= TOY_RARITY_COMMON && rarity <= TOY_RARITY_LEGENDARY)
        ? rarity : TOY_RARITY_COMMON
    formatex(buf, len, "%L", id, keys[_:key_idx])
}
