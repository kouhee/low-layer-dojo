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

## コミット前チェック（試験導入）

コミット時に、ステージ済み差分に対して次のチェックを実行できます。

- Gitleaksで秘密情報らしい値を検出
- 追加された行にメールアドレス形式の文字列がないか確認
- `git diff --cached --check` で空白の問題を確認

Debian/Ubuntuでは、まず `pre-commit`、Python 3、Goを用意します。Gitleaksのフックは初回実行時にネットワーク経由で取得・構築されるため、Goは設定したGitleaksのバージョンが要求する版を使用してください。

```sh
sudo apt update
sudo apt install -y pre-commit python3 golang-go
pre-commit install
pre-commit run --all-files
```

以後は `git commit` のたびにフックが実行されます。メールアドレス検査はステージ済み差分で新たに追加された行が対象です。氏名などメールアドレス以外の個人情報や、Gitのコミット作者情報までは検査しません。このフックはローカルでの予防策であり、CIやホスティングサービス側の保護機能の代替ではありません。
