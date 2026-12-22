"""NEW FILE. Checks 01_original_files against SHA256SUMS_ORIGINALS.txt."""
import hashlib,os
root=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); bad=0; n=0
for l in open(os.path.join(root,'01_original_files','SHA256SUMS_ORIGINALS.txt'),encoding='utf-8'):
    h,p=l.rstrip('\n').split('  ',1); n+=1
    if hashlib.sha256(open(os.path.join(root,'01_original_files',p),'rb').read()).hexdigest()!=h: bad+=1; print('MISMATCH',p)
print(n,'files checked,',bad,'mismatches'); raise SystemExit(bad>0)
