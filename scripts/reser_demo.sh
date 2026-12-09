set -e
cd "$(dirname "$0")/.."

if [ ! -f data/books_sample.txt ] || [ ! -f data/readers_sample.txt ] || [ ! -f data/loans_sample.txt ]; then
    echo "[LỖI] Thiếu file dữ liệu mẫu trong data/." >&2
    exit 1
fi

rm -f data/*.dat data/*.dat.tmp data/log.txt
rm -rf data/backup data/exports
echo "Đã đặt lại dữ liệu. Chạy ./library_app và chọn 'y' để nạp dữ liệu mẫu."
