#!/bin/bash

# 要统计的文件类型
file_types="*.c *.h *.cpp *.hpp"
# 宏关键词（可根据需要添加）
macros="CFG_FEATURE"

total_macros=0
echo "开始统计宏定义..."

# 遍历所有指定类型的文件
for type in $file_types; do
    # 使用 find 查找文件，并对每个文件执行 grep -c
    # -c 统计匹配的行数
    # -E 支持扩展正则
    # -e "($macros)" 用或关系匹配所有宏关键词
    # -w 匹配整个单词
    # -n 显示行号，用于调试
    find . -name "$type" -type f -print0 | while IFS= read -r -d $'\0' file; do
        count=$(grep -E -c "($macros)" "$file")
        if [ "$count" -gt 0 ]; then
            echo "  文件: $file, 宏数量: $count"
            total_macros=$((total_macros + count))
	else
	    #echo " 文件: $file, macros=0"
        fi
    done
done

echo "--------------------------"
echo "总宏数量: $total_macros"

