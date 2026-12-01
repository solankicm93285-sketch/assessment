# 🏏 Kick & Bat Turf — Booking System & Website (M3-A1)

**Live Website:** [https://<your-username>.github.io/kick-and-bat-turf/](https://<your-username>.github.io/kick-and-bat-turf/)

---

## 📌 Client Problem & Solution
Mr. Harshad Desai runs **Kick & Bat Turf**, a box-cricket facility in Bopal, Ahmedabad operating daily from **12:00 PM to 12:00 AM** (12 hourly slots). Previously, managing bookings on a physical whiteboard caused:
1. **Double-bookings** of the same time slot.
2. **Pricing mistakes**, such as forgetting the `+Rs. 200/hr` weekend surcharge or miscalculating the `10%` 3-hour discount.
3. **No daily revenue tracking** or occupancy visibility.

**Solution:**
- **M1 (Planning):** Kanban board with 7 user stories and a decision flowchart (`planning/`).
- **M2 (Player Website):** Responsive Bootstrap 5 landing page with live pricing, timings table, and HTML-validated booking form (`index.html`).
- **M3 (C Booking Console App):** Zero-warning C program (`program/turf.c`) with persistent storage (`bookings.txt`), conflict prevention, automated billing, cancellation refunds, and daily reports.

---

## 🌐 Website Preview
![Kick & Bat Turf Website Screenshot](website-screenshot.png)

---

## ⚙️ How to Compile & Run the C Program

1. Navigate to the `program` directory:
   ```bash
   cd program