#include "ResultsParser.h"

#include <cmath>
#include <filesystem>
#include <string>

#if AEPR_ENABLE_SQLITE
#include <sqlite3.h>
#endif

namespace aepr {

#if AEPR_ENABLE_SQLITE
namespace {
bool QueryDouble(sqlite3* db, const char* sql, double& outValue) {
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return false;
    }
    bool ok = false;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        outValue = sqlite3_column_double(stmt, 0);
        ok = true;
    }
    sqlite3_finalize(stmt);
    return ok;
}

void QueryMonthly(sqlite3* db, const char* sql, std::array<double, 12>& outValues) {
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return;
    }
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        const int month = sqlite3_column_int(stmt, 0);
        const double value = sqlite3_column_double(stmt, 1);
        if (month >= 1 && month <= 12) {
            outValues[static_cast<std::size_t>(month - 1)] += value;
        }
    }
    sqlite3_finalize(stmt);
}
}
#endif

bool ResultsParser::ParseSql(const std::filesystem::path& sqlPath, double totalAreaM2, SimulationSummary& outSummary, std::string& outError) const {
    outSummary = {};
    if (!std::filesystem::exists(sqlPath)) {
        outError = "SQLite results file not found.";
        return false;
    }

#if AEPR_ENABLE_SQLITE
    sqlite3* db = nullptr;
    if (sqlite3_open(sqlPath.string().c_str(), &db) != SQLITE_OK) {
        outError = "Unable to open SQLite database.";
        return false;
    }

    // Annual building level energy [J] from tabular end uses.
    double annualJ = 0.0;
    const char* annualSql =
        "SELECT COALESCE(SUM(Value), 0.0) "
        "FROM TabularDataWithStrings "
        "WHERE ReportName='AnnualBuildingUtilityPerformanceSummary' "
        "AND TableName='End Uses' "
        "AND Units='GJ';";
    if (QueryDouble(db, annualSql, annualJ)) {
        outSummary.annualTotalEnergyKWh = annualJ * 277.7777777778;  // GJ to kWh
    }

    const char* monthlyHeatingSql =
        "SELECT CAST(RowName AS INTEGER) AS MonthNum, SUM(Value) "
        "FROM TabularDataWithStrings "
        "WHERE ReportName='MonthlyReport' "
        "AND ColumnName LIKE '%Heating%' "
        "AND Units='GJ' "
        "GROUP BY MonthNum;";
    QueryMonthly(db, monthlyHeatingSql, outSummary.monthlyHeatingKWh);
    for (double& v : outSummary.monthlyHeatingKWh) v *= 277.7777777778;

    const char* monthlyCoolingSql =
        "SELECT CAST(RowName AS INTEGER) AS MonthNum, SUM(Value) "
        "FROM TabularDataWithStrings "
        "WHERE ReportName='MonthlyReport' "
        "AND ColumnName LIKE '%Cooling%' "
        "AND Units='GJ' "
        "GROUP BY MonthNum;";
    QueryMonthly(db, monthlyCoolingSql, outSummary.monthlyCoolingKWh);
    for (double& v : outSummary.monthlyCoolingKWh) v *= 277.7777777778;

    const char* peakHeatSql =
        "SELECT COALESCE(MAX(Value),0.0) "
        "FROM TabularDataWithStrings "
        "WHERE TableName='Zone Sensible Heating' AND Units='W';";
    QueryDouble(db, peakHeatSql, outSummary.peakHeatingW);

    const char* peakCoolSql =
        "SELECT COALESCE(MAX(Value),0.0) "
        "FROM TabularDataWithStrings "
        "WHERE TableName='Zone Sensible Cooling' AND Units='W';";
    QueryDouble(db, peakCoolSql, outSummary.peakCoolingW);

    sqlite3_close(db);
#else
    (void)totalAreaM2;
    outSummary.note = "SQLite support disabled at compile time (ENABLE_SQLITE=OFF).";
#endif

    if (totalAreaM2 > 0.0) {
        outSummary.euiKWhM2Yr = outSummary.annualTotalEnergyKWh / totalAreaM2;
    }
    if (std::abs(outSummary.annualTotalEnergyKWh) < 1e-9 && outSummary.note.empty()) {
        outSummary.note = "Could not resolve expected annual values from SQL schema; verify EnergyPlus output table names.";
    }
    return true;
}

}  // namespace aepr
