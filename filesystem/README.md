# Counting files in a folder

This is a  Python script that counts files and adds up their sizes. It uses os.walk to go through the folder and its subfolders. For each regular file, it adds 1 to the count and adds the files size in bytes to a running total. It skips symbolic links

## Running it

From this folder, run:

```sh
python3 count_files.py sample
wc -c sample/a.txt sample/sub/b.txt
```

There are two files in the test folder. One has `abc` in it and the other has `hello`. Each has a newline at the end, so they take up 4 and 6 bytes. The second file is inside `sub`, which makes it easy to tell if the script missed a folder.

The script found both files and printed `Total bytes: 10`. That matches the 10 bytes from `wc -c`. [Screenshot of the run](run.png)
