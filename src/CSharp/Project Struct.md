```text
MiniCalculator/
├── MiniCalculator.sln                  # 解决方案文件
├── src/
│   ├── MiniCalculator.Core/            # 类库项目 (.dll)，纯计算逻辑，方便复用和测试
│   │   ├── MiniCalculator.Core.csproj
│   │   ├── TokenType.cs                # 枚举（原 operation_struct.hpp）
│   │   ├── Token.cs                    # record / struct（原 operation_struct.hpp）
│   │   ├── Tokenizer.cs                # 词法分析器（原 operation_tokenize.hpp）
│   │   └── Parser.cs                   # 递归下降解析器（原 operation_parser.hpp）
│   │
│   └── MiniCalculator.Cli/             # 控制台项目，引用 Core
│       ├── MiniCalculator.Cli.csproj
│       ├── Program.cs                  # 程序入口（原 main.cpp）
│       └── ConsoleHelper.cs            # 打印 Header 等 UI 工具（原 assets/uti.cpp）
│
└── tests/
    └── MiniCalculator.Tests/           # 单元测试项目 (xUnit/NUnit)，引用 Core
        ├── MiniCalculator.Tests.csproj
        ├── TokenizerTests.cs           # 原 testcases/TestTokenizer.cpp
        └── ParserTests.cs              # 原 testcases/TestParser.cpp
```