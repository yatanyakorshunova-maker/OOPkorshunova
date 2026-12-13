import requests
import streamlit as st

API_URL = "http://localhost:8080/api"

st.set_page_config(
    page_title="Cinema Booking",
    layout="wide"
)

st.markdown("""
<style>
    .block-container {
        padding-top: 2.5rem;
        padding-bottom: 3rem;
        max-width: 1100px;
    }

    html, body, [class*="css"] {
        font-family: 'Inter', -apple-system, BlinkMacSystemFont, sans-serif;
    }

    /* ---------- Header ---------- */
    .main-title {
        font-size: 2.5rem;
        font-weight: 800;
        letter-spacing: -0.03em;
        background: linear-gradient(90deg, #6366f1 0%, #8b5cf6 55%, #ec4899 100%);
        -webkit-background-clip: text;
        -webkit-text-fill-color: transparent;
        background-clip: text;
        margin-bottom: 0.25rem;
        line-height: 1.1;
    }
    .main-subtitle {
        color: #6b7280;
        font-size: 1rem;
        margin-bottom: 2.5rem;
    }

    /* ---------- Section headers ---------- */
    .section-label {
        display: inline-block;
        font-size: 0.7rem;
        font-weight: 700;
        text-transform: uppercase;
        letter-spacing: 0.14em;
        color: #8b5cf6;
        margin-top: 2rem;
        margin-bottom: 0.25rem;
    }
    .section-title {
        font-size: 1.3rem;
        font-weight: 700;
        color: #111827;
        margin-bottom: 1rem;
        letter-spacing: -0.01em;
    }

    /* ---------- Buttons ---------- */
    .stButton > button {
        border-radius: 10px;
        font-weight: 600;
        font-size: 0.9rem;
        padding: 0.45rem 0.2rem;
        transition: all 0.15s ease;
        border: 1.5px solid #e5e7eb;
        background: #ffffff;
        color: #374151;
        box-shadow: 0 1px 2px rgba(0,0,0,0.02);
    }
    .stButton > button:hover:not(:disabled) {
        border-color: #8b5cf6;
        color: #6d28d9;
        transform: translateY(-1px);
        box-shadow: 0 4px 12px rgba(139,92,246,0.18);
    }
    .stButton > button[kind="primary"] {
        background: linear-gradient(135deg, #6366f1, #8b5cf6);
        border-color: transparent;
        color: #ffffff;
        box-shadow: 0 4px 12px rgba(99,102,241,0.35);
    }
    .stButton > button[kind="primary"]:hover:not(:disabled) {
        box-shadow: 0 6px 18px rgba(99,102,241,0.45);
    }
    .stButton > button:disabled {
        background: #f3f4f6;
        border-color: #e5e7eb;
        color: #d1d5db;
        box-shadow: none;
    }

    /* ---------- Metrics ---------- */
    [data-testid="stMetric"] {
        background: linear-gradient(180deg, #ffffff, #f9fafb);
        border: 1px solid #eef0f4;
        border-radius: 14px;
        padding: 16px 20px;
        box-shadow: 0 1px 3px rgba(0,0,0,0.03);
    }
    [data-testid="stMetricLabel"] {
        color: #6b7280 !important;
        font-size: 0.72rem !important;
        font-weight: 600 !important;
        text-transform: uppercase;
        letter-spacing: 0.06em;
    }
    [data-testid="stMetricValue"] {
        font-weight: 700 !important;
        color: #111827 !important;
        font-size: 1.35rem !important;
    }

    /* ---------- Screen ---------- */
    .cinema-screen {
        text-align: center;
        padding: 14px 16px 18px 16px;
        margin: 24px auto 36px auto;
        max-width: 640px;
        background: linear-gradient(180deg, #1f2937 0%, #111827 100%);
        border-radius: 10px 10px 20px 20px;
        color: #e5e7eb;
        font-weight: 700;
        letter-spacing: 10px;
        font-size: 0.8rem;
        box-shadow: 0 15px 40px -12px rgba(31,41,55,0.55);
        position: relative;
    }
    .cinema-screen::before {
        content: '';
        position: absolute;
        top: 0; left: 0; right: 0;
        height: 3px;
        background: linear-gradient(90deg, transparent, #8b5cf6, #ec4899, #8b5cf6, transparent);
        border-radius: 10px 10px 0 0;
    }

    /* ---------- Legend ---------- */
    .legend {
        display: flex;
        justify-content: center;
        gap: 28px;
        margin: 22px 0 8px 0;
        flex-wrap: wrap;
        padding: 14px 20px;
        background: #f9fafb;
        border-radius: 12px;
        border: 1px solid #eef0f4;
    }
    .legend-item {
        display: inline-flex;
        align-items: center;
        gap: 9px;
        font-size: 0.85rem;
        color: #4b5563;
        font-weight: 500;
    }
    .legend-btn {
        display: inline-flex;
        align-items: center;
        justify-content: center;
        min-width: 42px;
        padding: 4px 10px;
        border-radius: 8px;
        font-weight: 600;
        font-size: 0.78rem;
        background: #ffffff;
        border: 1.5px solid #e5e7eb;
        color: #374151;
    }
    .legend-btn-selected {
        background: linear-gradient(135deg, #6366f1, #8b5cf6);
        border-color: transparent;
        color: #ffffff;
    }
    .legend-btn-taken {
        background: #f3f4f6;
        border-color: #e5e7eb;
        color: #d1d5db;
    }

    /* ---------- Cards ---------- */
    [data-testid="stVerticalBlockBorderWrapper"] {
        border-radius: 14px !important;
        border: 1px solid #eef0f4 !important;
        transition: box-shadow 0.15s ease;
    }
    [data-testid="stVerticalBlockBorderWrapper"]:hover {
        box-shadow: 0 4px 16px rgba(0,0,0,0.05);
    }

    hr {
        margin: 2.5rem 0 !important;
        border: none !important;
        border-top: 1px solid #eef0f4 !important;
    }

    .row-label {
        font-weight: 600;
        font-size: 0.82rem;
        color: #9ca3af;
        text-align: center;
        padding-top: 8px;
        letter-spacing: 0.03em;
    }
</style>
""", unsafe_allow_html=True)

st.markdown('<div class="main-title">Cinema Booking</div>', unsafe_allow_html=True)
st.markdown('<div class="main-subtitle">Система бронирования мест в кинотеатре</div>', unsafe_allow_html=True)


# ---------------- API ----------------

def api_get(endpoint):
    response = requests.get(f"{API_URL}{endpoint}", timeout=5)
    response.raise_for_status()
    return response.json()


def api_post(endpoint, data):
    response = requests.post(f"{API_URL}{endpoint}", json=data, timeout=5)
    try:
        result = response.json()
    except ValueError:
        result = {}
    if not response.ok:
        raise RuntimeError(result.get("error", "Ошибка запроса"))
    return result


def api_delete(endpoint):
    response = requests.delete(f"{API_URL}{endpoint}", timeout=5)
    result = response.json()
    if not response.ok:
        raise RuntimeError(result.get("error", "Ошибка запроса"))
    return result


def section(label, title):
    st.markdown(
        f'<div class="section-label">{label}</div>'
        f'<div class="section-title">{title}</div>',
        unsafe_allow_html=True
    )


# ---------------- Подключение ----------------

try:
    api_get("/health")
except requests.RequestException:
    st.error("Не удалось подключиться к серверу.")
    st.info("Убедитесь, что CinemaBooking запущен в другом терминале.")
    st.stop()

try:
    sessions = api_get("/sessions")
except Exception as error:
    st.error(f"Ошибка загрузки сеансов: {error}")
    st.stop()

if not sessions:
    st.warning("Нет доступных сеансов.")
    st.stop()


# ---------------- Шаг 1 ----------------

section("Шаг 1", "Выберите фильм")

movies = sorted(set(item["movie"] for item in sessions))

selected_movie = st.selectbox(
    "Фильм",
    movies,
    key="selected_movie",
    label_visibility="collapsed"
)

movie_sessions = [item for item in sessions if item["movie"] == selected_movie]


# ---------------- Шаг 2 ----------------

section("Шаг 2", "Выберите сеанс")

session_options = {
    f'{item["date_time"]} · {item["hall"]}': item
    for item in movie_sessions
}

selected_session_name = st.selectbox(
    "Дата, время и зал",
    list(session_options.keys()),
    label_visibility="collapsed"
)

current_session = session_options[selected_session_name]
session_id = current_session["id"]

col1, col2, col3 = st.columns(3)
col1.metric("Фильм", current_session["movie"])
col2.metric("Длительность", f'{current_session["duration"]} мин.')
col3.metric("Базовая цена", f'{current_session["base_price"]:.0f} ₽')

st.divider()


# ---------------- Места ----------------

try:
    seats = api_get(f"/sessions/{session_id}/seats")
except Exception as error:
    st.error(f"Ошибка получения мест: {error}")
    st.stop()


# ---------------- Шаг 3 ----------------

section("Шаг 3", "Выберите место")

st.markdown('<div class="cinema-screen">Э К Р А Н</div>', unsafe_allow_html=True)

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

    columns[0].markdown(
        f'<div class="row-label">{row_number}</div>',
        unsafe_allow_html=True
    )

    for index, seat in enumerate(row_seats, start=1):
        is_vip = seat["type"].strip().upper() == "VIP"

        is_selected = (
            selected_seat is not None
            and selected_seat["session_id"] == session_id
            and selected_seat["row"] == seat["row"]
            and selected_seat["number"] == seat["number"]
        )

        if not seat["available"]:
            label = f"× {seat['number']}"
            disabled = True
        elif is_selected:
            label = f"● {seat['number']}"
            disabled = False
        elif is_vip:
            label = f"◆ {seat['number']}"
            disabled = False
        else:
            label = str(seat["number"])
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


st.markdown("""
<div class="legend">
    <span class="legend-item"><span class="legend-btn">5</span> Обычное</span>
    <span class="legend-item"><span class="legend-btn">◆ 5</span> VIP</span>
    <span class="legend-item"><span class="legend-btn legend-btn-selected">● 5</span> Выбрано</span>
    <span class="legend-item"><span class="legend-btn legend-btn-taken">× 5</span> Занято</span>
</div>
""", unsafe_allow_html=True)


# ---------------- Шаг 4 ----------------

selected_seat = st.session_state[selection_key]

st.divider()
section("Шаг 4", "Подтверждение бронирования")

if selected_seat is None:
    st.info("Нажмите на свободное место на схеме зала.")
else:
    seat_type = selected_seat["type"]

    col1, col2, col3 = st.columns(3)
    col1.metric("Ряд", selected_seat["row"])
    col2.metric("Место", selected_seat["number"])
    col3.metric("Стоимость", f'{selected_seat["price"]:.0f} ₽')

    st.markdown(
        f'<p style="color:#6b7280;margin-top:0.5rem;">'
        f'Тип места: <b style="color:#111827;">{seat_type}</b></p>',
        unsafe_allow_html=True
    )

    if st.button("Забронировать билет", type="primary", use_container_width=True):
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
            st.success(f'Бронирование №{booking["id"]} успешно создано!')
            st.rerun()

        except Exception as error:
            st.error(f"Не удалось создать бронирование: {error}")


# ---------------- Мои бронирования ----------------

st.divider()
section("История", "Мои бронирования")

try:
    bookings = api_get("/bookings")
    active_bookings = [b for b in bookings if b["active"]]

    if not active_bookings:
        st.info("Активных бронирований пока нет.")

    for booking in active_bookings:
        for ticket in booking["tickets"]:
            with st.container(border=True):
                col1, col2 = st.columns([3, 1])

                session_info = next(
                    (s for s in sessions if s["id"] == ticket["session_id"]),
                    None
                )

                col1.markdown(
                    f'<div style="font-weight:700;color:#111827;margin-bottom:0.5rem;">'
                    f'Бронирование №{booking["id"]}</div>',
                    unsafe_allow_html=True
                )

                if session_info:
                    col1.markdown(
                        f'<div style="color:#4b5563;font-size:0.9rem;">{session_info["movie"]}</div>'
                        f'<div style="color:#9ca3af;font-size:0.85rem;margin-bottom:0.5rem;">'
                        f'{session_info["date_time"]} · {session_info["hall"]}</div>',
                        unsafe_allow_html=True
                    )

                col1.markdown(
                    f'<div style="color:#4b5563;font-size:0.9rem;">'
                    f'Ряд {ticket["row"]}, место {ticket["seat_number"]}</div>'
                    f'<div style="color:#8b5cf6;font-weight:600;font-size:0.95rem;">'
                    f'{ticket["price"]:.0f} ₽</div>',
                    unsafe_allow_html=True
                )

                if col2.button(
                    "Отменить",
                    key=f'cancel_{booking["id"]}_{ticket["ticket_id"]}',
                    use_container_width=True
                ):
                    try:
                        api_delete(f'/bookings/{booking["id"]}')
                        st.success("Бронирование отменено.")
                        st.rerun()
                    except Exception as error:
                        st.error(f"Ошибка отмены: {error}")

except Exception as error:
    st.error(f"Ошибка загрузки бронирований: {error}")