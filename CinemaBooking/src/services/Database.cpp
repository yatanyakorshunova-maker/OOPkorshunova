#include "services/Database.h"

#include <stdexcept>
#include <string>
#include <vector>

// При первом запуске создаём таблицы, если их ещё нет.
Database::Database(const std::string& filename) {
    if (sqlite3_open(filename.c_str(), &db_) != SQLITE_OK) {
        std::string error = db_ ? sqlite3_errmsg(db_) : "Cannot open database";

        if (db_) {
            sqlite3_close(db_);
        }

        db_ = nullptr;
        throw std::runtime_error(error);
    }

    execute("PRAGMA foreign_keys = ON;");

    execute(
        "CREATE TABLE IF NOT EXISTS bookings ("
        "id INTEGER PRIMARY KEY,"
        "active INTEGER NOT NULL DEFAULT 1"
        ");"
    );

    execute(
        "CREATE TABLE IF NOT EXISTS tickets ("
        "id INTEGER PRIMARY KEY,"
        "booking_id INTEGER NOT NULL,"
        "session_id INTEGER NOT NULL,"
        "seat_row INTEGER NOT NULL,"
        "seat_number INTEGER NOT NULL,"
        "price REAL NOT NULL,"
        "FOREIGN KEY (booking_id) REFERENCES bookings(id)"
        ");"
    );
}

Database::~Database() {
    if (db_) {
        sqlite3_close(db_);
    }
}

// Общий метод для выполнения SQL-команд без получения результата.
void Database::execute(const std::string& sql) {
    char* errorMessage = nullptr;

    if (sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, &errorMessage) != SQLITE_OK) {
        std::string error = errorMessage ? errorMessage : sqlite3_errmsg(db_);
        sqlite3_free(errorMessage);
        throw std::runtime_error(error);
    }
}

// Бронь и её билеты записываются в одной транзакции.
// Так в базе не останется бронирования без билета при ошибке.
void Database::saveBooking(const Booking& booking) {
    execute("BEGIN TRANSACTION;");

    try {
        sqlite3_stmt* bookingStmt = nullptr;

        const char* bookingSql =
            "INSERT INTO bookings (id, active) VALUES (?, ?);";

        if (sqlite3_prepare_v2(db_, bookingSql, -1, &bookingStmt, nullptr) != SQLITE_OK) {
            throw std::runtime_error(sqlite3_errmsg(db_));
        }

        sqlite3_bind_int(bookingStmt, 1, booking.getId());
        sqlite3_bind_int(bookingStmt, 2, booking.isActive() ? 1 : 0);

        if (sqlite3_step(bookingStmt) != SQLITE_DONE) {
            std::string error = sqlite3_errmsg(db_);
            sqlite3_finalize(bookingStmt);
            throw std::runtime_error(error);
        }

        sqlite3_finalize(bookingStmt);

        const char* ticketSql =
            "INSERT INTO tickets "
            "(id, booking_id, session_id, seat_row, seat_number, price) "
            "VALUES (?, ?, ?, ?, ?, ?);";

        for (const Ticket& ticket : booking.getTickets()) {
            sqlite3_stmt* ticketStmt = nullptr;

            if (sqlite3_prepare_v2(db_, ticketSql, -1, &ticketStmt, nullptr) != SQLITE_OK) {
                throw std::runtime_error(sqlite3_errmsg(db_));
            }

            sqlite3_bind_int(ticketStmt, 1, ticket.getId());
            sqlite3_bind_int(ticketStmt, 2, booking.getId());
            sqlite3_bind_int(ticketStmt, 3, ticket.getSessionId());
            sqlite3_bind_int(ticketStmt, 4, ticket.getRow());
            sqlite3_bind_int(ticketStmt, 5, ticket.getSeatNumber());
            sqlite3_bind_double(ticketStmt, 6, ticket.getPrice());

            if (sqlite3_step(ticketStmt) != SQLITE_DONE) {
                std::string error = sqlite3_errmsg(db_);
                sqlite3_finalize(ticketStmt);
                throw std::runtime_error(error);
            }

            sqlite3_finalize(ticketStmt);
        }

        execute("COMMIT;");
    } catch (...) {
        // Если что-то пошло не так, отменяем все изменения этой транзакции.
        try {
            execute("ROLLBACK;");
        } catch (...) {
        }

        throw;
    }
}

// При отмене не удаляем запись, а меняем её статус.
void Database::cancelBooking(int bookingId) {
    sqlite3_stmt* stmt = nullptr;

    const char* sql =
        "UPDATE bookings SET active = 0 WHERE id = ? AND active = 1;";

    if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        throw std::runtime_error(sqlite3_errmsg(db_));
    }

    sqlite3_bind_int(stmt, 1, bookingId);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
        std::string error = sqlite3_errmsg(db_);
        sqlite3_finalize(stmt);
        throw std::runtime_error(error);
    }

    int changed = sqlite3_changes(db_);
    sqlite3_finalize(stmt);

    if (changed == 0) {
        throw std::runtime_error("Booking not found or already cancelled");
    }
}

// Загружаем билеты вместе со статусом их бронирования.
std::vector<StoredTicket> Database::loadTickets() {
    std::vector<StoredTicket> result;
    sqlite3_stmt* stmt = nullptr;

    const char* sql =
        "SELECT b.id, t.id, t.session_id, t.seat_row, "
        "t.seat_number, t.price, b.active "
        "FROM bookings b "
        "JOIN tickets t ON b.id = t.booking_id "
        "ORDER BY b.id, t.id;";

    if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        throw std::runtime_error(sqlite3_errmsg(db_));
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        result.push_back({
            sqlite3_column_int(stmt, 0),
            sqlite3_column_int(stmt, 1),
            sqlite3_column_int(stmt, 2),
            sqlite3_column_int(stmt, 3),
            sqlite3_column_int(stmt, 4),
            sqlite3_column_double(stmt, 5),
            sqlite3_column_int(stmt, 6) == 1
        });
    }

    sqlite3_finalize(stmt);
    return result;
}
