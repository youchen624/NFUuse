-- 作業額外需求 A：在 tMember 資料表新增電話 (fPhone) 與地址 (fAddress) 欄位
-- 注意：此專案中的 App_Data\dbShoppingCar.mdf 已執行過本腳本；
-- 若您之後重新下載原始 dbShoppingCar.mdf，請在 SQL Server 物件總管或查詢視窗中執行以下語法。

IF COL_LENGTH('dbo.tMember', 'fPhone') IS NULL
BEGIN
    ALTER TABLE dbo.tMember ADD fPhone NVARCHAR(50) NULL;
END
GO

IF COL_LENGTH('dbo.tMember', 'fAddress') IS NULL
BEGIN
    ALTER TABLE dbo.tMember ADD fAddress NVARCHAR(100) NULL;
END
GO
