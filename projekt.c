#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>
#include <unistd.h>

#define VERSION "v1.0.1"

const char* C_TEMPLATE = 
    "#include <stdio.h>\n\n"
    "int main() {\n"
    "    printf(\"hello\\n\");\n"
    "    return 0;\n"
    "}\n";

const char* PY_TEMPLATE = 
    "#!/usr/bin/env python3\n\n"
    "def main():\n"
    "    print(\"Py3\")\n\n"
    "if __name__ == \"__main__\":\n"
    "    main()\n";

const char* SH_TEMPLATE = 
    "#!/bin/bash\n\n"
    "echo \"Hello from Bash!\"\n";

void print_help() 
{
    printf("Usage: alap <template_id> [option]\n");
    printf("alap %s\n\n", VERSION);
    printf("Available options:\n");
    printf("  -h, --help      show this help\n");
    printf("  -v, --version   version info\n");
    printf("  --stdout        don't create source file, print result to stdout\n\n");
    printf("Available templates:\n");
    printf("  c       - C source code [main.c]\n");
    printf("  py      - Python 3 source code [main.py]\n");
    printf("  sh      - Bash source code [main.sh]\n");
}

int write_template(const char* filename,const char* content,int to_stdout)
{
    if(to_stdout) 
    {
        printf("%s",content);
        return 0;
    }
    if(access(filename,F_OK)==0) 
    {
        fprintf(stderr,"Error: the file '%s' already exists\n",filename);
        return 1;
    }
    FILE *f=fopen(filename,"w");
    if(f==NULL) 
    {
        perror("Error opening file");
        return 1;
    }
    fprintf(f,"%s",content);
    fclose(f);
    printf("# '%s' was created\n",filename);
    return 0;
}
int main(int argc,char *argv[]) {
    int opt;
    int use_stdout=0;
    static struct option long_options[]={
        {"help", no_argument, 0, 'h'},
        {"version", no_argument, 0, 'v'},
        {"stdout", no_argument, 0, 1},
        {0, 0, 0, 0}
    };
    int long_index=0;
    while ((opt=getopt_long(argc, argv, "hv",long_options,&long_index))!= -1)
    {
        switch(opt) 
        {
            case 'h': print_help(); return 0;
            case 'v': printf("alap version %s\n", VERSION);
            return 0;
            case 1: use_stdout = 1;
            break;
            default: return 1;
        }
    }
    if(optind>=argc) 
    {
        print_help();
        return 0;
    }
    char *template_id = argv[optind];
    if(strcmp(template_id, "c") == 0) 
    {
        return write_template("main.c",C_TEMPLATE,use_stdout);

    } 
    else if(strcmp(template_id,"py")==0) 
    {
        return write_template("main.py",PY_TEMPLATE,use_stdout);
    } 
    else if(strcmp(template_id,"sh")==0) 
    {
        return write_template("main.sh",SH_TEMPLATE,use_stdout);
    } 
    else 
    {
        fprintf(stderr,"Unknown template: %s\n",template_id);
        return 1;
    }
    return 0;
}