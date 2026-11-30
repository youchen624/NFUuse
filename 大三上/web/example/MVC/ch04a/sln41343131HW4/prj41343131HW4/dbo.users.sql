CREATE TABLE [dbo].[users]
(
	[id] INT NOT NULL PRIMARY KEY IDENTITY(1,1),
    [username] VARCHAR(64) NOT NULL UNIQUE,
    [password] NVARCHAR(256) NOT NULL,
    [email] NVARCHAR(255),
    [created_at] DATETIME2 DEFAULT GETDATE(),
    [avatar] NVARCHAR(512)
)
