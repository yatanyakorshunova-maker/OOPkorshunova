
import requests
import streamlit as st

API_URL = "http://localhost:8080/api"

st.set_page_config(
    page_title="Cinema Booking",
    page_icon="🎬",
    layout="wide"
)

st.title("🎬 Cinema Booking")
st.caption("Система бронирования мест в кинотеатре")

# ---------------- API ----------------

def api_get(endpoint):
    response = requests.get(f"{API_URL}{endpoint}", timeout=5)
    response.raise_for_status()
    return response.json()


def api_post(endpoint, data):
    response = requests.post(
        f"{API_URL}{endpoint}",
        json=data,
        timeout=5
    )
    try:
        result = response.json()
    except ValueError:
        result = {}

    if not response.ok:
        raise RuntimeError(result.get("error", "Ошибка запроса"))

    return result


def api_delete(endpoint):
    response = requests.delete(
        f"{API_URL}{endpoint}",
        timeout=5
    )
    result = response.json()

    if not response.ok:
        raise RuntimeError(result.get("error", "Ошибка запроса"))

    return result


# ---------------- Подключение ----------------

try:
    api_get("/health")
except requests.RequestException:
    st.error("Не удалось подключиться к C++ серверу.")
    st.info("Убедись, что CinemaBooking запущен в другом терминале.")
    st.stop()


try:
    sessions = api_get("/sessions")
except Exception as error:
    st.error(f"Ошибка загрузки сеансов: {error}")
    st.stop()


if not sessions:
    st.warning("Нет доступных сеансов.")
    st.stop()


# ---------------- Выбор фильма ----------------

st.subheader("1. Выберите фильм")

movies = sorted(set(item["movie"] for item in sessions))

selected_movie = st.selectbox(
    "Фильм",
    movies,
    key="selected_movie"
)

movie_sessions = [
    item for item in sessions
    if item["movie"] == selected_movie
]


# ---------------- Выбор сеанса ----------------

st.subheader("2. Выберите сеанс")

session_options = {
    f'{item["date_time"]} | {item["hall"]}': item
    for item in movie_sessions
}

selected_session_name = st.selectbox(
    "Дата, время и зал",
    list(session_options.keys())
)

current_session = session_options[selected_session_name]
session_id = current_session["id"]

# Информация о фильме и сеансе

col1, col2, col3 = st.columns(3)

col1.metric("Фильм", current_session["movie"])
col2.metric("Длительность", f'{current_session["duration"]} мин.')
col3.metric("Базовая цена", f'{current_session["base_price"]:.0f} ₽')

st.divider()


# ---------------- Получение мест ----------------

try:
    seats = api_get(f"/sessions/{session_id}/seats")
except Exception as error:
    st.error(f"Ошибка получения мест: {error}")
    st.stop()


# ---------------- Схема зала ----------------

st.subheader("3. Выберите место")

st.markdown(
    """
    <div style="
        text-align:center;
        padding:12px;
        margin:10px 0 25px 0;
        background:#555;
        border-radius:10px;
        color:white;
        font-weight:bold;
        letter-spacing:5px;">
        Э К Р А Н
    </div>
    """,
    unsafe_allow_html=True
)

# Выбранное место хранится отдельно для каждого сеанса.
selection_key = "selected_seat"

if selection_key not in st.session_state:
    st.session_state[selection_key] = None

selected_seat = st.session_state[selection_key]

if selected_seat is not None and selected_seat["session_id"] != session_id:
    st.session_state[selection_key] = None
    selected_seat = None

rows = sorted(set(seat["row"] for seat in seats))

for row_number in rows:
    row_seats = sorted(
        [seat for seat in seats if seat["row"] == row_number],
        key=lambda seat: seat["number"]
    )

    columns = st.columns(len(row_seats) + 1)

    columns[0].markdown(f"**Ряд {row_number}**")

    for index, seat in enumerate(row_seats, start=1):
        is_vip = seat["type"].strip().upper() == "VIP"

        seat_id = (session_id, seat["row"], seat["number"])

        is_selected = (
            selected_seat is not None
            and selected_seat["session_id"] == session_id
            and selected_seat["row"] == seat["row"]
            and selected_seat["number"] == seat["number"]
        )

        if not seat["available"]:
            label = f"🟥 {seat['number']}"
            disabled = True
        elif is_selected:
            label = f"⭐ {seat['number']}"
            disabled = False
        elif is_vip:
            label = f"🟪 {seat['number']}"
            disabled = False
        else:
            label = f"🟩 {seat['number']}"
            disabled = False

        if columns[index].button(
            label,
            key=f"seat_{session_id}_{seat['row']}_{seat['number']}",
            disabled=disabled,
            use_container_width=True,
            type="primary" if is_selected else "secondary"
        ):
            if is_selected:
                st.session_state[selection_key] = None
            else:
                st.session_state[selection_key] = {
                    "session_id": session_id,
                    "row": seat["row"],
                    "number": seat["number"],
                    "price": seat["price"],
                    "type": seat["type"]
                }

            st.rerun()


st.caption("🟩 Обычное · 🟪 VIP · ⭐ Выбрано · 🟥 Занято")

# ---------------- Информация о выборе ----------------

selected_seat = st.session_state[selection_key]

st.divider()
st.subheader("4. Подтверждение бронирования")

if selected_seat is None:
    st.info("Нажмите на свободное место на схеме зала.")
else:
    seat_type = selected_seat["type"]

    col1, col2, col3 = st.columns(3)

    col1.metric("Ряд", selected_seat["row"])
    col2.metric("Место", selected_seat["number"])
    col3.metric("Стоимость", f'{selected_seat["price"]:.0f} ₽')

    st.write(f"Тип места: **{seat_type}**")

    if st.button("Забронировать билет", type="primary"):
        try:
            result = api_post(
                "/bookings",
                {
                    "session_id": session_id,
                    "row": selected_seat["row"],
                    "seat_number": selected_seat["number"]
                }
            )

            booking = result["booking"]

            st.session_state[selection_key] = None

            st.success(
                f'Бронирование №{booking["id"]} успешно создано!'
            )

            st.rerun()

        except Exception as error:
            st.error(f"Не удалось создать бронирование: {error}")


# ---------------- Мои бронирования ----------------

st.divider()
st.subheader("Мои бронирования")

try:
    bookings = api_get("/bookings")

    active_bookings = [
        booking for booking in bookings
        if booking["active"]
    ]

    if not active_bookings:
        st.info("Активных бронирований пока нет.")

    for booking in active_bookings:
        for ticket in booking["tickets"]:
            with st.container(border=True):
                col1, col2 = st.columns([3, 1])

                session_info = next(
                    (
                        item for item in sessions
                        if item["id"] == ticket["session_id"]
                    ),
                    None
                )

                col1.markdown(
                    f'**Бронирование №{booking["id"]}**'
                )

                if session_info:
                    col1.write(
                        f'Фильм: {session_info["movie"]}'
                    )
                    col1.write(
                        f'Сеанс: {session_info["date_time"]}'
                    )

                col1.write(
                    f'Ряд {ticket["row"]}, место {ticket["seat_number"]}'
                )
                col1.write(
                    f'Стоимость: {ticket["price"]:.0f} ₽'
                )

                if col2.button(
                    "Отменить",
                    key=f'cancel_{booking["id"]}_{ticket["ticket_id"]}'
                ):
                    try:
                        api_delete(f'/bookings/{booking["id"]}')
                        st.success("Бронирование отменено.")
                        st.rerun()
                    except Exception as error:
                        st.error(f"Ошибка отмены: {error}")

except Exception as error:
    st.error(f"Ошибка загрузки бронирований: {error}")
