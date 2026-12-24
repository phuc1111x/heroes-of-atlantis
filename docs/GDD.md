# Heroes of Atlantis — Game Design Document (GDD)

## 1. Tổng quan (Overview)
- **Tên game**: Heroes of Atlantis
- **Hệ máy mục tiêu**: Game Boy Advance (`.gba` ROM) — chạy mượt trên **Trimui Brick Pro** (RetroArch mGBA/gpSP) và máy GBA thật; hướng tới bọc WebAssembly để chơi online trên trình duyệt ở giai đoạn 2.
- **Thể loại**: RPG nhập vai, cày hầm ngục (Dungeon Crawler) & **build đồ** (Loot & Gear Optimization).
- **Cảm hứng**: *Heroes of Atlantis* (`hofa.mobi` / `teeda.ru`) — không khí thần thoại Atlantis cổ đại, hầm ngục kho báu, đấu trường PvP và tinh thần bang hội.

---

## 2. Hệ thống Nhân vật (Classes)
Người chơi chọn 1 trong 3 lớp nhân vật khởi đầu:
1. **Warrior (Chiến binh)**: Máu cao, Giáp dày, chuyên vũ khí cận chiến & khiên.
2. **Mage (Pháp sư)**: Sát thương phép & Mana cao, chuyên trượng & ngọc cổ ngữ.
3. **Rogue (Sát thủ / Cung thủ)**: Tốc độ & Tỉ lệ chí mạng (Crit) cao, né tránh tốt.

### Chỉ số cốt lõi (Core Stats)
- `HP` (Máu tối đa)
- `ATK` (Sức tấn công vật lý/phép)
- `DEF` (Phòng thủ giảm sát thương)
- `SPD` (Tốc độ lượt đánh)
- `CRIT` (% Chí mạng)

---

## 3. Hệ thống Trang bị & Build Đồ (Loot & Gear)
Mỗi nhân vật có **5 ô trang bị**:
- `Weapon` (Vũ khí)
- `Armor` (Áo giáp)
- `Helmet` (Mũ / Vương miện)
- `Ring` (Nhẫn)
- `Amulet` (Dây chuyền)

### Độ hiếm (Rarity)
- **Common** (Trắng): 0–1 dòng phụ
- **Uncommon** (Xanh lá): 1–2 dòng phụ
- **Rare** (Xanh dương): 2–3 dòng phụ
- **Epic** (Tím): 3–4 dòng phụ
- **Legendary** (Cam/Vàng): 4 dòng phụ + hiệu ứng đặc biệt (Hút máu, Phản đòn, Xuyên giáp...)

---

## 4. Vòng lặp Gameplay (Core Loop)
1. **Town / Hub (Thành Atlantis)**: Xem chỉ số, thay/so sánh trang bị, cường hóa đồ, hồi máu, vào Đấu trường Link Cable.
2. **Dungeon (Hầm ngục)**: Đi qua các tầng quái vật, đánh Boss tầng để rơi rương đồ hiếm.
3. **Combat (Chiến đấu theo lượt)**:
   - Giao diện tối giản, điều khiển bằng D-Pad + nút `A` (Chọn), `B` (Quay lại).
   - Hành động: `Attack`, `Skill`, `Guard`, `Potion`.
   - Phù hợp hoàn hảo cho **GBA Link Cable** vì mỗi lượt chỉ cần đồng bộ vài byte dữ liệu!

---

## 5. Kiến trúc Multiplayer / Online
- **Giai đoạn 1 (GBA ROM + Link Cable)**:
  - Sử dụng `bn::link` của Butano (SIO Multiplay).
  - Giao thức gói tin gọn 16-bit/packet: đồng bộ seed RNG, hành động từng lượt (Attack/Skill/Guard), và trao đổi chỉ số Hero khi bắt đầu trận PvP 1v1 hoặc Co-op Dungeon.
- **Giai đoạn 2 (Web Wrapper / Netplay)**:
  - Chạy ROM trên giả lập GBA (mGBA-wasm / RetroArch Netplay) để truyền dữ liệu Link Cable qua Internet (WebSocket / WebRTC).
