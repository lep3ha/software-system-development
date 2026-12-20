/*! @file statistics_storage.hpp
Файловое хранилище общей статистики игроков. */

#ifndef RPS_STATISTICS_STORAGE_HPP
#define RPS_STATISTICS_STORAGE_HPP

#include <map>
#include <string>
#include <string_view>

#include "model/game.hpp"


namespace rps {

/// Проверяет длину имени, пробелы по краям и отсутствие управляющих байтов ASCII.
bool validPlayerName(std::string_view player);

/*! Хранит общие результаты по имени игрока.
@details Сервер загружает файл при запуске и использует один экземпляр
хранилища для всех игровых соединений. Каждая строка файла содержит
победы, поражения, ничьи и имя игрока, разделённые табуляцией. */
class StatisticsStorage {
public:
    /// Загружает файл статистики, если он существует.
    /// @throw std::runtime_error При ошибке чтения.
    explicit StatisticsStorage(const std::string& path);

    /// Возвращает общую статистику или нулевой счёт для нового игрока.
    Score get(const std::string& player) const;

    /// Учитывает раунд в общей статистике и сохраняет изменения.
    /// @details При ошибке сохранения прежняя статистика остаётся в силе.
    /// @throw std::runtime_error При ошибке сохранения.
    void record(const std::string& player, Outcome outcome);

private:
    void save() const;

    std::string _path;                   ///< Путь к файлу статистики.
    std::map<std::string, Score> _players; ///< Общая статистика по именам.
};

} // namespace rps


#endif // RPS_STATISTICS_STORAGE_HPP
