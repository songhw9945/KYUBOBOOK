# 📚 KYUBOBOOK — 온라인 주문 및 재고 관리 시스템
### Online Order & Inventory Management System (Admin Part)

> 고객의 온라인 주문부터 관리자의 출고 승인, 물류 창고 하드웨어를 통한
> 출고 프로세스까지 전 과정을 실시간으로 동기화한 **H/W–S/W 통합 스마트 물류 인프라** 프로젝트입니다.
>
> 본 저장소는 전체 시스템 중 제가 담당한 **DB 설계 + 관리자(MFC) 출고 제어 파트**를 담은 작업물입니다.

**🎬 시연 영상 / Demo:** https://youtu.be/HyRz8xcIJSg

---

## 🧩 My Role — 담당 역할

본 admin 앱은 **팀 공통 MFC 틀**(로그인 / 회원·재고·리뷰·공지 탭 / 커스텀 UI 컨트롤) 위에,
제가 **DB 설계**와 **출고 제어·예외 처리 파이프라인**을 구현하는 방식으로 진행되었습니다.

### ✅ 제가 직접 구현한 부분 (My Contribution)

| 파일 | 내용 |
|------|------|
| `database/*.sql` | MySQL 7개 테이블 스키마 설계 및 정규화 |
| `CDBManager.cpp/.h` | Railway MySQL ODBC 연동 모듈 |
| `COrderTab.cpp/.h` | **출고 제어 탭 — 핵심 담당** |

#### COrderTab — 출고 제어 및 예외 처리 (핵심)

- **출고 승인 (`OnBnClickedDispatchApprove`)**
  '결제완료' 상태를 검증한 뒤 `HardwareStatus`를 '대기'로 전환합니다.
  이 변경이 트리거가 되어 C# 제어 시스템이 라즈베리파이로 TCP 출고 명령을
  자동 송신합니다. → **S/W–H/W 연동의 시작점**

- **강제 완료 (`OnBnClickedForceDone`)**
  네트워크 끊김·센서 오염 등으로 신호가 누락돼 주문이 멈추는 데드락에 대비해,
  상태를 '완료'로 직접 동기화하는 **예외 복구 로직**을 구현했습니다.

- **주문 취소 (`OnBnClickedOrderCancel`)**
  재고 부족·상품 훼손 등 출고 불가 상황에서 `HardwareStatus`·`OrderStatus`를
  '취소'로 일괄 변경해 **트랜잭션을 안전하게 철회**합니다.

- **자동 새로고침 (`OnTimer`)** + 처리 로그 패널에 타임스탬프 실시간 기록.

### 🤝 팀 공통 틀 (Team Base)

로그인(`CLoginDlg`), 회원 관리(`CMemberTab`), 재고 관리(`CStockTab`),
리뷰 관리(`CReviewTab`), 공지(`CNotifyTab`), 커스텀 컨트롤(`CColorHeaderCtrl`,
`CColorListCtrl`) 등은 팀이 함께 구성한 공통 기반입니다.
빌드 및 전체 흐름 재현을 위해 함께 포함했습니다.

---

## 🏗️ System Architecture

```
[고객 웹(Flask)] → 주문 생성 (HardwareStatus = '승인대기')
        │
        ▼
[관리자 앱(MFC)] → 출고 승인 → HardwareStatus = '대기'
        │
        ▼
[제어 시스템(C#)] → 5초 주기 DB 폴링 → 상태 변경 감지
        │  TCP 명령 전송
        ▼
[Raspberry Pi] → 로터리 드럼 / 컨베이어 벨트 자동 출고
```

> 웹 트랜잭션 데이터가 물리적 임베디드 모듈(로터리 드럼, 컨베이어 벨트) 제어로
> 유기적으로 이어지는 **데이터 파이프라인**을 구축했습니다.

---

## 🗄️ Database Design — MySQL

**Railway 클라우드 MySQL**을 상시 운영 서버로 사용하여, 모든 컴포넌트가
**공통 DB**를 통해 실시간으로 데이터를 공유하도록 설계했습니다.

### 테이블 구성 (7 Tables)
`Member` · `Book` · `Cart` · `Purchase` · `PurchaseItem` · `Review` · `QnA` (+ `AttendanceLog`)

### 설계 포인트
- 이커머스(도서 주문) 도메인의 정확한 **트랜잭션 관리**와 스마트 창고 H/W(로터리
  드럼·컨베이어) 실시간 연동을 위해, 물리적 공정 상태 데이터를 수용할 수 있는 아키텍처 설계
- 리뷰·QnA·장바구니 등 테이블 간 **관계성(1:N, N:M)** 정규화
- 주문 테이블(`Purchase`)과 상세 품목 테이블(`PurchaseItem`)을 **1:N 관계**로 분리하여
  데이터 중복 방지 및 다중 품목 주문 구조 설계
- **'저장된 구역'** 컬럼을 추가 설계하여 창고 내 상품의 물리적 위치(예: 소설→A 창고)를
  매핑, 자동 반출되도록 구현

### 실행 순서 (Execution Order)
```sql
USE railway;
SOURCE database/01_schema.sql;
SOURCE database/03_books_data.sql;
SOURCE database/02_sample_data.sql;
```

---

## 🖥️ Build & Run — 빌드 및 실행

### 요구 사항
- Visual Studio 2022 (MFC 워크로드 설치)
- MySQL 8.0 (로컬 또는 클라우드)
- **MySQL ODBC 8.0 Unicode Driver** (DSN 등록 없이 직접 연결)

### 실행 절차
1. 본인 MySQL에 `database/` 의 SQL 파일을 위 순서대로 실행합니다.
2. `db_config.sample.ini` 를 복사해 **`db_config.ini`** 로 이름을 바꾸고 실제 접속 정보를 채웁니다.
   ```ini
   [Database]
   Server   = localhost
   Port     = 3306
   Database = railway
   UID      = root
   PWD      = your_password_here
   ```
3. Visual Studio 에서 솔루션을 빌드합니다.
4. 생성된 실행 파일(`x64\Release\` 등)과 **같은 폴더에 `db_config.ini` 를 둡니다.**
5. 앱을 실행하면 `CDBManager` 가 `db_config.ini` 를 읽어 DB에 접속합니다.

> 💡 접속 정보는 코드에 하드코딩하지 않고 `db_config.ini` 로 분리했습니다.
> `db_config.ini` 는 `.gitignore` 에 등록되어 저장소에 포함되지 않습니다.

---

## 🔧 Tech Stack

| 구분 | 기술 |
|------|------|
| Database | MySQL 8.0 (Railway Cloud) |
| Admin App | C++ / MFC (Visual Studio 2022) |
| 연동 | TCP/IP, ODBC |

> 전체 시스템 기준 사용 기술: MFC, Flask, HTML, C#, Python, MySQL, Raspberry Pi

---

## 🛠️ Trouble Shooting — 문제 해결 및 개선

### 1. 하드웨어 끼임 문제 (Hardware Jam)
- **문제**: 출고 동작 시 제품 박스가 보관 창고와 로터리 드럼 사이에 끼이는 문제 발생
- **해결**: 로터리 드럼에 박스를 창고 내부로 밀어주는 부품을 설치하여 끼임 방지
- **느낀 점**: 하드웨어의 구체적 설계 및 프로토타입을 통한 **설계 검증의 중요성**을 깨달음

### 2. 로컬 DB 동기화 한계 (Local DB Limitation)
- **문제**: 로컬 DB 사용으로 정보 수정 시 팀원 간 반영에 어려움을 겪음
- **해결**: **Railway 클라우드 서비스**를 활용하여 상시 운영 서버에서 공통 DB 사용
- **느낀 점**: 로컬 환경은 정보 동기화와 협업에 한계가 있음을 체감했고,
  공통 DB 도입으로 **데이터 일관성과 실시간 반영의 중요성**을 깨달음

---

## ⚠️ Security Note

DB 접속 정보(host/port/password)는 저장소에 커밋하지 마세요.
접속 정보는 `db_config.ini` 로 분리되어 있으며 `.gitignore` 가 이를 막아줍니다.
