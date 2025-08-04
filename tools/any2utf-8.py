import os
import codecs
import chardet
import argparse

def convert_to_utf8_with_bom(filepath):
    """
    Converts a file to UTF-8 with a BOM.
    """
    try:
        with open(filepath, 'rb') as f:
            raw_data = f.read()
        
        result = chardet.detect(raw_data)
        encoding = result['encoding']

        if encoding:
            print(f"正在转换文件: {filepath} 从 {encoding} 到带签名的UTF-8")
            try:
                # Decode the content using the detected encoding
                decoded_content = raw_data.decode(encoding)
                
                # Write the content back to the file with UTF-8-BOM encoding
                with codecs.open(filepath, 'w', encoding='utf-8-sig') as f:
                    f.write(decoded_content)
                print(f"成功转换: {filepath}")
            except (UnicodeDecodeError, UnicodeEncodeError) as e:
                print(f"转换文件 {filepath} 失败: {e}")
        else:
            print(f"无法检测文件 {filepath} 的编码，跳过。")
    except IOError as e:
        print(f"无法读取文件 {filepath}: {e}")
    except Exception as e:
        print(f"处理文件 {filepath} 时发生未知错误: {e}")

def main():
    """
    Main function to parse arguments and walk the directory.
    """
    parser = argparse.ArgumentParser(description="将指定目录下所有.cpp和.h文件转换为带签名的UTF-8编码。")
    parser.add_argument("directory", help="要转换文件的目录路径。")
    args = parser.parse_args()

    if not os.path.isdir(args.directory):
        print(f"错误: 指定的路径不是一个有效的目录: {args.directory}")
        return

    print(f"开始转换目录: {args.directory} 下的.cpp和.h文件...")
    for root, _, files in os.walk(args.directory):
        for file in files:
            if file.endswith(('.cpp', '.h')):
                filepath = os.path.join(root, file)
                convert_to_utf8_with_bom(filepath)
    print("所有符合条件的文件转换完成。")

if __name__ == "__main__":
    main()
