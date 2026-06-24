#include "pch.h"
#include "CDBManager.h"

CDBManager::CDBManager() : m_hEnv(NULL), m_hDbc(NULL), m_hStmt(NULL) {}

CDBManager::~CDBManager() { Disconnect(); }

// ============================================================
//  db_config.ini 에서 접속 정보 로드
//  - 실행 파일(.exe)과 같은 폴더에 db_config.ini 가 있어야 합니다.
//  - 파일이 없거나 항목이 비면 false 를 반환합니다.
// ============================================================
bool CDBManager::LoadConfig()
{
    // 실행 파일 경로 기준으로 db_config.ini 위치 결정
    wchar_t exePath[MAX_PATH] = {};
    GetModuleFileNameW(NULL, exePath, MAX_PATH);

    std::wstring iniPath(exePath);
    size_t pos = iniPath.find_last_of(L"\\/");
    if (pos != std::wstring::npos)
        iniPath = iniPath.substr(0, pos + 1);
    iniPath += L"db_config.ini";

    wchar_t buf[256] = {};

    GetPrivateProfileStringW(L"Database", L"Server", L"", buf, 256, iniPath.c_str());
    m_server = buf;

    GetPrivateProfileStringW(L"Database", L"Port", L"3306", buf, 256, iniPath.c_str());
    m_port = buf;

    GetPrivateProfileStringW(L"Database", L"Database", L"", buf, 256, iniPath.c_str());
    m_database = buf;

    GetPrivateProfileStringW(L"Database", L"UID", L"", buf, 256, iniPath.c_str());
    m_uid = buf;

    GetPrivateProfileStringW(L"Database", L"PWD", L"", buf, 256, iniPath.c_str());
    m_pwd = buf;

    if (m_server.empty() || m_database.empty() || m_uid.empty()) {
        AfxMessageBox(L"db_config.ini 를 찾을 수 없거나 접속 정보가 비어 있습니다.\n"
                      L"실행 파일과 같은 폴더에 db_config.ini 를 두고 값을 채워주세요.");
        return false;
    }
    return true;
}

bool CDBManager::Connect()
{
    if (!LoadConfig())
        return false;

    // 환경 핸들 생성
    SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &m_hEnv);
    SQLSetEnvAttr(m_hEnv, SQL_ATTR_ODBC_VERSION, (void*)SQL_OV_ODBC3, 0);

    // 연결 핸들 생성
    SQLAllocHandle(SQL_HANDLE_DBC, m_hEnv, &m_hDbc);

    // DSN 없이 직접 연결 문자열 구성 (DSN-less connection)
    // MySQL ODBC 드라이버가 설치되어 있어야 합니다.
    std::wstring connStr =
        L"Driver={MySQL ODBC 8.0 Unicode Driver};"
        L"Server=" + m_server + L";"
        L"Port=" + m_port + L";"
        L"Database=" + m_database + L";"
        L"User=" + m_uid + L";"
        L"Password=" + m_pwd + L";"
        L"Option=3;";

    SQLRETURN ret = SQLDriverConnectW(m_hDbc, NULL,
        (SQLWCHAR*)connStr.c_str(), SQL_NTS,
        NULL, 0, NULL, SQL_DRIVER_NOPROMPT);

    if (ret != SQL_SUCCESS && ret != SQL_SUCCESS_WITH_INFO) {
        AfxMessageBox(L"DB 연결 실패!");
        return false;
    }

    // 구문 핸들 생성
    SQLAllocHandle(SQL_HANDLE_STMT, m_hDbc, &m_hStmt);
    return true;
}

void CDBManager::Disconnect()
{
    if (m_hStmt) { SQLFreeHandle(SQL_HANDLE_STMT, m_hStmt); m_hStmt = NULL; }
    if (m_hDbc) { SQLDisconnect(m_hDbc); SQLFreeHandle(SQL_HANDLE_DBC, m_hDbc); m_hDbc = NULL; }
    if (m_hEnv) { SQLFreeHandle(SQL_HANDLE_ENV, m_hEnv); m_hEnv = NULL; }
}

bool CDBManager::ExecuteQuery(const std::wstring& query)
{
    SQLFreeStmt(m_hStmt, SQL_CLOSE);
    SQLRETURN ret = SQLExecDirectW(m_hStmt, (SQLWCHAR*)query.c_str(), SQL_NTS);
    return (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO);
}

bool CDBManager::Fetch()
{
    return SQLFetch(m_hStmt) == SQL_SUCCESS;
}

std::wstring CDBManager::GetData(int col)
{
    SQLWCHAR buf[512] = {};
    SQLLEN len = 0;
    SQLGetData(m_hStmt, col, SQL_C_WCHAR, buf, sizeof(buf), &len);
    return (len > 0) ? std::wstring(buf) : L"";
}
