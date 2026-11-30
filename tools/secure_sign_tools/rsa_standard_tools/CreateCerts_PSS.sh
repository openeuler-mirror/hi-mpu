#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2025-2025. All rights reserved.

set -e

#要求openssl版本>=1.1.1
echo "*** 1. Create Root CA ***"
openssl req -sigopt rsa_padding_mode:pss -sigopt rsa_pss_saltlen:-1 -new -nodes -utf8 -sha256 -days 36500 -batch -x509 \
    -config x509_rootca.cnf -outform PEM -out rootca.pem -keyout rootca_pri.pem
openssl x509 -sigopt rsa_padding_mode:pss -sigopt rsa_pss_saltlen:-1 \
    -in rootca.pem -inform pem -outform der -out rootca.der

echo "*** 2. Create Signing Certificate ***"
openssl genrsa -out signcert_pri.pem 4096
openssl req -sigopt rsa_padding_mode:pss -sigopt rsa_pss_saltlen:-1 -new \
    -config x509_signcert.cnf -out signcert.csr -key signcert_pri.pem
openssl x509 -sigopt rsa_padding_mode:pss -sigopt rsa_pss_saltlen:-1 -req \
    -in signcert.csr -CA rootca.pem -CAkey rootca_pri.pem -CAcreateserial \
    -out signcert.pem -days 3650 -extensions extensions -extfile x509_signcert.cnf
openssl x509 -sigopt rsa_padding_mode:pss -sigopt rsa_pss_saltlen:-1 \
    -in signcert.pem -inform pem -outform der -out signcert.der

echo "*** 3. Create Timestamp Certificate ***"
openssl genrsa -out tsa_pri.pem 4096
openssl req -sigopt rsa_padding_mode:pss -sigopt rsa_pss_saltlen:-1 -new \
    -config x509_tsa.cnf -out tsa.csr -key tsa_pri.pem
openssl x509 -sigopt rsa_padding_mode:pss -sigopt rsa_pss_saltlen:-1 -req \
    -in tsa.csr -CA rootca.pem -CAkey rootca_pri.pem -CAcreateserial \
    -out tsa.pem -days 3650 -extensions extensions -extfile x509_tsa.cnf
openssl x509 -sigopt rsa_padding_mode:pss -sigopt rsa_pss_saltlen:-1 \
    -in tsa.pem -inform pem -outform der -out tsa.der

echo "*** 4. Create CRL ***"
openssl ca -gencrl -sigopt rsa_padding_mode:pss -sigopt rsa_pss_saltlen:-1 \
    -key rootca_pri.pem -cert rootca.pem -out crl.pem -config x509_crl.cnf
openssl crl -in crl.pem -inform pem -outform der -out cms.crl

echo "*** 5. Create sig CRL ***"
openssl ca -gencrl -sigopt rsa_padding_mode:pss -sigopt rsa_pss_saltlen:-1 \
    -key signcert_pri.pem -cert signcert.pem -out sign_crl.pem -config x509_signcert_crl.cnf
openssl crl -in sign_crl.pem -inform pem -outform der -out sign.crl

echo "*** 6. Package crl ***"
cat cms.crl sign.crl signcert.der > crldata_g2.crl

echo "=== All done ==="