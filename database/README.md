# 🗄️ Database — MySQL Schema

KYUBOBOOK 시스템의 공통 데이터베이스 설계 파일입니다.
**Railway 클라우드 MySQL**을 상시 운영 서버로 사용하여 모든 컴포넌트가 공통 DB를 공유합니다.

## 실행 순서 (Execution Order)

> ⚠️ 순서가 중요합니다. 스키마 → 도서 데이터 → 샘플 데이터 순으로 실행하세요.

```sql
USE railway;
SOURCE 01_schema.sql;       -- 테이블 스키마 (7 tables)
SOURCE 03_books_data.sql;   -- 도서 데이터
SOURCE 02_sample_data.sql;  -- 회원/주문 샘플 데이터
```

## 테이블 구성 (7 Tables)

| 테이블 | 설명 |
|--------|------|
| `Member` | 회원 정보 |
| `Book` | 도서 정보 (저장된 구역 컬럼 포함) |
| `Cart` | 장바구니 |
| `Purchase` | 주문 (HardwareStatus / OrderStatus) |
| `PurchaseItem` | 주문 상세 품목 (Purchase와 1:N) |
| `Review` | 도서 리뷰 |
| `QnA` | 문의 |
| `AttendanceLog` | 출석 체크 로그 |

## 설계 포인트

- 주문(`Purchase`)과 상세 품목(`PurchaseItem`)을 **1:N**으로 분리하여 다중 품목 주문 구조 설계
- 리뷰·QnA·장바구니 등 테이블 간 **관계성(1:N, N:M)** 정규화
- `Purchase.HardwareStatus` 가 하드웨어 출고 파이프라인의 상태 기준값
  (`승인대기` → `대기` → `완료` / `취소`)
- **'저장된 구역'** 컬럼으로 창고 내 상품의 물리적 위치를 매핑하여 자동 반출 구현

## 참고

- 로컬/클라우드 어느 MySQL 에서도 위 순서대로 실행하면 재현됩니다.
- 클라우드 운영 시 `DROP DATABASE` / `CREATE DATABASE` / `USE` 구문은
  관리형 스키마와 충돌할 수 있으니 환경에 맞게 조정하세요.
