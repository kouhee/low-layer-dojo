# Low-Layer Dojo

低レイヤーの動作を、小さな再現可能な実験で確認するリポジトリです。コードは実装言語ではなく、調べるテーマごとにまとめています。

## テーマ

- [`cache/`](cache/): 配列アクセスの局所性とキャッシュのシミュレーション
  - [`locality/`](cache/locality/): C・Fortran・Pythonで2次元配列アクセスを比較
  - [`cachegrind/`](cache/cachegrind/): Cachegrindのカウンターを使った実験
- [`floating-point/`](floating-point/): 浮動小数点の実験
  - [`c/`](floating-point/c/): アーキテクチャやコンパイル設定を変えて結果を比較
  - [`python/`](floating-point/python/): Pythonの `float` と拡張精度の例
- [`tcp/`](tcp/): TCPの動作を隔離環境で確認する実験
- [`basics/`](basics/): 言語の基本的な動作確認用サンプル

各テーマの実行方法と必要なツールは、それぞれのREADMEを参照してください。
