#pragma once
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <string>

class CDBManager
{
public:
    CDBManager();
    ~CDBManager();

    bool Connect();
    void Disconnect();
    bool ExecuteQuery(const std::wstring& query);
    bool Fetch();
    std::wstring GetData(int col);

private:
    // db_config.ini 에서 접속 정보를 읽어옵니다.
    bool LoadConfig();

    SQLHENV  m_hEnv;
    SQLHDBC  m_hDbc;
    SQLHSTMT m_hStmt;

    // 접속 정보 (db_config.ini 에서 로드)
    std::wstring m_server;
    std::wstring m_port;
    std::wstring m_database;
    std::wstring m_uid;
    std::wstring m_pwd;
};
